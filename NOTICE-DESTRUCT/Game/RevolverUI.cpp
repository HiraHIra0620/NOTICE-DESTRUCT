#include "stdafx.h"
#include "RevolverUI.h"
#include "Itme.h"
#include "ItmeManager.h"

bool RevolverUI::Start()
{
	m_position = Vector3(-1500.0f, 0.0f, 0.0f);
	m_belltRender0.SetPosition(m_position);
	m_belltRender1.SetPosition(m_position);
	m_belltRender2.SetPosition(m_position);
	m_belltRender3.SetPosition(m_position);
	m_belltRender4.SetPosition(m_position);
	m_belltRender5.SetPosition(m_position);

	m_cylinderRender.SetPosition(m_position);
	m_commandBaseRender.SetPosition(m_position);
	m_commandWaku.SetPosition(m_position);
	m_commandARender.SetPosition(m_position);
	m_commandBRender.SetPosition(m_position);
	m_commandXRender.SetPosition(m_position);
	m_commandYRender.SetPosition(m_position);

	return true;
}



void RevolverUI::Update()
{
	m_itmeManager = FindGO<ItmeManager>("itmeManager");
	m_itme = FindGO<Itme>("itme");
	if (m_itme == nullptr || m_itmeManager == nullptr)
	{
		return;
	}

	m_cylinderRender.SetPosition(Vector3(0.0f + m_slideOffsetX, 0.0f, 0.0f));
	m_commandBaseRender.SetPosition(Vector3(-320.0f + m_slideOffsetX, 0.0f, 0.0f));
	m_commandARender.SetPosition(Vector3(-500.0f + m_slideOffsetX, 0.0f, 0.0f));
	m_commandBRender.SetPosition(Vector3(-400.0f + m_slideOffsetX, 0.0f, 0.0f));
	m_commandXRender.SetPosition(Vector3(-300.0f + m_slideOffsetX, 0.0f, 0.0f));
	m_commandYRender.SetPosition(Vector3(-200.0f + m_slideOffsetX, 0.0f, 0.0f));


	CylinderAndBlletMove();
	
	Slide();

	m_wakuRot.AddRotationDegZ(1.0f);
	m_commandWaku.SetRotation(m_wakuRot);

	m_rotation.SetRotationDegZ(m_cylinderAngle);
	m_cylinderRender.SetRotation(m_rotation);

	
	m_belltRender0.Update();
	m_belltRender1.Update();
	m_belltRender2.Update();
	m_belltRender3.Update();
	m_belltRender4.Update();
	m_belltRender5.Update();

	m_cylinderRender.Update();
	m_commandBaseRender.Update();
	m_commandWaku.Update();
	m_commandARender.Update();
	m_commandBRender.Update();
	m_commandXRender.Update();
	m_commandYRender.Update();
}

void RevolverUI::SetUIOpen(bool isOpen)
{
	m_isUIOpen = isOpen;

	if (m_isUIOpen)
	{
		m_slideTargetX = m_showOffsetX;
	}
	else
	{
		m_slideTargetX = m_hideOffsetX;
	}
}

void RevolverUI::Slide()
{
	m_slideOffsetX +=
		(m_slideTargetX - m_slideOffsetX) * m_slideSpeed;

	if (fabsf(m_slideTargetX - m_slideOffsetX) < 0.1f)
	{
		m_slideOffsetX = m_slideTargetX;
	}
}

void RevolverUI::CommandCollar(int selct)
{
	switch (selct)
	{
	default:
		m_commandWaku.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.0f));
		m_commandWaku.SetPosition(Vector3(-500.0f + m_slideOffsetX, 0.0f, 0.0f));

		m_commandARender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));
		m_commandBRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));
		m_commandXRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));
		m_commandYRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));

		break;

	case 0:
		m_commandWaku.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 5.0f));
		m_commandWaku.SetPosition(Vector3(-500.0f + m_slideOffsetX, 0.0f, 0.0f));

		m_commandARender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.5f));
		m_commandBRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));
		m_commandXRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));
		m_commandYRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));

		break;

	case 1:
		m_commandWaku.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 5.0f));
		m_commandWaku.SetPosition(Vector3(-400.0f + m_slideOffsetX, 0.0f, 0.0f));

		m_commandARender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));
		m_commandBRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.5f));
		m_commandXRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));
		m_commandYRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));

		break;

	case 2:
		m_commandWaku.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 5.0f));
		m_commandWaku.SetPosition(Vector3(-300.0f + m_slideOffsetX, 0.0f, 0.0f));

		m_commandARender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));
		m_commandBRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));
		m_commandXRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.5f));
		m_commandYRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));

		break;

	case 3:
		m_commandWaku.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 5.0f));
		m_commandWaku.SetPosition(Vector3(-200.0f + m_slideOffsetX, 0.0f, 0.0f));

		m_commandARender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));
		m_commandBRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));
		m_commandXRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));
		m_commandYRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.5f));

		break;
	}
}

void RevolverUI::CylinderAndBlletMove()
{
	///
	// 回転の処琁E
	///

	float targetAngle = (-60.0f * m_itme->m_currentChamber);
	m_cylinderAngle += (targetAngle - m_cylinderAngle) * 0.1;
	
	int MAX_AMMO = m_itme->MAX_AMMO;

	for (int i = 0;i < MAX_AMMO;i++)
	{
		float angle = (60.0f * i + m_cylinderAngle)-270;
		float redian = Math::DegToRad(angle);

		Vector3 position = m_cylinderCenter;

		position.x += cosf(redian) * m_bulletRadius;
		position.y += sinf(redian) * m_bulletRadius;

		position.x += m_slideOffsetX;

		m_bulletRenders[i]->SetPosition(position);
		m_bulletRenders[i]->Update();
	}
}


void RevolverUI::Render(RenderContext&rc)
{
	///
	// UI描画
	///
	int MAX_AMMO = m_itme->MAX_AMMO;
	m_commandBaseRender.Draw(rc);
	m_cylinderRender.Draw(rc);
	
	m_commandWaku.Draw(rc);
	m_commandARender.Draw(rc);
	m_commandBRender.Draw(rc);
	m_commandXRender.Draw(rc);
	m_commandYRender.Draw(rc);

	for (int i = 0; i < MAX_AMMO; i++)
	{
		if (m_itme->m_chambers[i] != ChamberState::Empty)
		{
			m_bulletRenders[i]->Draw(rc);
		}
	}
}
