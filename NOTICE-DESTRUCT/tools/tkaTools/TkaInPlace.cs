using System;
using System.Collections.Generic;
using System.IO;
using System.Text;

public static class TkaInPlace
{
    class Tka
    {
        public uint numKey, numEvent;
        public List<uint> bone = new List<uint>();
        public List<float> time = new List<float>();
        public List<float[]> mat = new List<float[]>(); // 12 floats (row0..row3)
        public int eventBytes;
        public int bytes;
        public byte[] raw;
    }

    static Tka Load(string path)
    {
        byte[] b = File.ReadAllBytes(path);
        int p = 0;
        Tka t = new Tka();
        t.numKey = BitConverter.ToUInt32(b, p); p += 4;
        t.numEvent = BitConverter.ToUInt32(b, p); p += 4;
        for (int e = 0; e < t.numEvent; e++)
        {
            p += 4;
            uint len = BitConverter.ToUInt32(b, p); p += 4;
            p += (int)len + 1;
        }
        t.eventBytes = p;
        for (uint k = 0; k < t.numKey; k++)
        {
            t.bone.Add(BitConverter.ToUInt32(b, p)); p += 4;
            t.time.Add(BitConverter.ToSingle(b, p)); p += 4;
            float[] m = new float[12];
            for (int i = 0; i < 12; i++) m[i] = BitConverter.ToSingle(b, p + i * 4);
            p += 48;
            t.mat.Add(m);
        }
        t.bytes = p;
        t.raw = b;
        return t;
    }

    static void Span(Tka t, int boneNo, out float[] lo, out float[] hi, out int n)
    {
        lo = new float[] { float.MaxValue, float.MaxValue, float.MaxValue };
        hi = new float[] { float.MinValue, float.MinValue, float.MinValue };
        n = 0;
        for (int k = 0; k < t.bone.Count; k++)
        {
            if (t.bone[k] != (uint)boneNo) continue;
            n++;
            for (int a = 0; a < 3; a++)
            {
                float v = t.mat[k][9 + a];
                if (v < lo[a]) lo[a] = v;
                if (v > hi[a]) hi[a] = v;
            }
        }
    }

    /// <summary>
    /// Scan every bone's translation span and report the ones that look like root motion.
    /// </summary>
    public static string Scan(string path)
    {
        Tka t = Load(path);
        var sb = new StringBuilder();
        var maxBone = 0u;
        for (int k = 0; k < t.bone.Count; k++) if (t.bone[k] > maxBone) maxBone = t.bone[k];
        var span = new float[maxBone + 1, 3];
        var lo = new float[maxBone + 1, 3];
        var hi = new float[maxBone + 1, 3];
        var seen = new bool[maxBone + 1];
        for (int b = 0; b <= maxBone; b++)
            for (int a = 0; a < 3; a++) { lo[b, a] = float.MaxValue; hi[b, a] = float.MinValue; }
        for (int k = 0; k < t.bone.Count; k++)
        {
            uint b = t.bone[k];
            seen[b] = true;
            for (int a = 0; a < 3; a++)
            {
                float v = t.mat[k][9 + a];
                if (v < lo[b, a]) lo[b, a] = v;
                if (v > hi[b, a]) hi[b, a] = v;
            }
        }
        for (int b = 0; b <= maxBone; b++)
            for (int a = 0; a < 3; a++) span[b, a] = seen[b] ? hi[b, a] - lo[b, a] : 0f;
        float dur = t.time.Count > 0 ? t.time[t.time.Count - 1] : 0f;
        sb.Append("  " + Path.GetFileName(path).PadRight(16) + " keys=" + t.numKey.ToString().PadRight(6) + " dur=" + dur.ToString("F2") + "s");
        string worst = "";
        for (int b = 0; b <= maxBone; b++)
        {
            float m = Math.Max(span[b, 0], Math.Max(span[b, 1], span[b, 2]));
            if (m > 1f) worst += " bone" + b + "[" + span[b, 0].ToString("F1") + "/" + span[b, 1].ToString("F1") + "/" + span[b, 2].ToString("F1") + "]";
        }
        sb.AppendLine(worst.Length > 0 ? "  <-- translation:" + worst : "  (in place)");
        return sb.ToString();
    }

    /// <summary>
    /// Translation span (X,Y,Z) of the given bone in the clip.
    /// </summary>
    public static float[] SpanOf(string path, int boneNo)
    {
        Tka t = Load(path);
        float[] lo, hi; int n;
        Span(t, boneNo, out lo, out hi, out n);
        if (n == 0) return new float[] { 0f, 0f, 0f };
        return new float[] { hi[0] - lo[0], hi[1] - lo[1], hi[2] - lo[2] };
    }

    /// <summary>
    /// Remove horizontal (X/Y) translation from the root bone so the clip plays in place.
    /// Z (up axis in this project) is kept so the vertical bob survives.
    /// </summary>
    public static string Run(string path, bool apply, float anchorX, float anchorY, bool useBind)
    {
        return RunBone(path, apply, 0);
    }

    /// <summary>
    /// Same as Run but for an explicit bone index.
    /// </summary>
    public static string RunBone(string path, bool apply, int boneNo)
    {
        Tka t = Load(path);
        var sb = new StringBuilder();
        int fileLen = (int)new FileInfo(path).Length;
        sb.AppendLine("FILE " + Path.GetFileName(path) + " keys=" + t.numKey + " events=" + t.numEvent + " parsed=" + t.bytes + "/" + fileLen);
        if (t.bytes != fileLen) sb.AppendLine("  !! WARNING: parsed size != file size");

        int rootKeys = 0;
        for (int k = 0; k < t.bone.Count; k++) if (t.bone[k] == (uint)boneNo) rootKeys++;
        if (rootKeys == 0) { sb.AppendLine("  no bone " + boneNo + " keys -> nothing to do"); return sb.ToString(); }

        float[] lo0, hi0; int n0;
        Span(t, boneNo, out lo0, out hi0, out n0);
        sb.AppendLine("---- before ----");
        sb.AppendLine("  bone" + boneNo + " keys=" + n0 + " span X=" + (hi0[0] - lo0[0]).ToString("F2") + " Y=" + (hi0[1] - lo0[1]).ToString("F2") + " Z=" + (hi0[2] - lo0[2]).ToString("F2"));

        int first = -1;
        for (int k = 0; k < t.bone.Count; k++) if (t.bone[k] == (uint)boneNo) { first = k; break; }
        float ax = t.mat[first][9];
        float ay = t.mat[first][10];
        sb.AppendLine("  anchor X=" + ax.ToString("F3") + " Y=" + ay.ToString("F3") + " (first key)");

        int changed = 0;
        for (int k = 0; k < t.bone.Count; k++)
        {
            if (t.bone[k] != (uint)boneNo) continue;
            if (t.mat[k][9] != ax || t.mat[k][10] != ay) changed++;
            t.mat[k][9] = ax;
            t.mat[k][10] = ay;
        }
        sb.AppendLine("  patched keys=" + changed);

        float[] lo1, hi1; int n1;
        Span(t, boneNo, out lo1, out hi1, out n1);
        sb.AppendLine("---- after ----");
        sb.AppendLine("  bone" + boneNo + " keys=" + n1 + " span X=" + (hi1[0] - lo1[0]).ToString("F2") + " Y=" + (hi1[1] - lo1[1]).ToString("F2") + " Z=" + (hi1[2] - lo1[2]).ToString("F2"));

        if (apply)
        {
            byte[] outB = new byte[t.bytes];
            Array.Copy(t.raw, outB, t.bytes);
            int p = t.eventBytes;
            for (int k = 0; k < t.bone.Count; k++)
            {
                p += 8;
                for (int i = 0; i < 12; i++)
                {
                    byte[] f = BitConverter.GetBytes(t.mat[k][i]);
                    outB[p + i * 4] = f[0]; outB[p + i * 4 + 1] = f[1];
                    outB[p + i * 4 + 2] = f[2]; outB[p + i * 4 + 3] = f[3];
                }
                p += 48;
            }
            string bak = path + ".bak";
            if (!File.Exists(bak)) File.Copy(path, bak);
            File.WriteAllBytes(path, outB);
            sb.AppendLine("WROTE " + path + " (" + outB.Length + " bytes, backup: " + bak + ")");
        }
        else sb.AppendLine("(dry run, not written)");
        return sb.ToString();
    }
}
