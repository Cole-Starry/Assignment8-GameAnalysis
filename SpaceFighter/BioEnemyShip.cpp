#include <iostream>
#include <string>
#include "BioEnemyShip.h"
#include "Level.h"

using namespace std;

BioEnemyShip::BioEnemyShip()
{
	SetSpeed(150);
	SetMaxHitPoints(1);
	SetCollisionRadius(20);
}
float SpinY = 1;
void BioEnemyShip::Update(const GameTime& gameTime)
{
	if (IsActive())
	{
		float x = sin(gameTime.GetTotalTime() * Math::PI + GetIndex());
		x *= GetSpeed() * gameTime.GetElapsedTime() * 1.4f;
		double time = static_cast<int>(gameTime.GetTotalTime()) % 10;
		if (time < 5)
		{
			SpinY = 1;
		}
		else {
			SpinY = -1;
		}
		TranslatePosition(x, (x * SpinY) + (GetSpeed() * gameTime.GetElapsedTime()));
		if (!IsOnScreen()) Deactivate();
	}

	EnemyShip::Update(gameTime);
}


void BioEnemyShip::Draw(SpriteBatch& spriteBatch)
{
	if (IsActive())
	{
		const float alpha = GetCurrentLevel()->GetAlpha();
		spriteBatch.Draw(m_pTexture, GetPosition(), Color::WHITE * alpha, m_pTexture->GetCenter(), Vector2::ONE, Math::PI, 1);
	}
}
