//---- 自分のヘッダー ----
#include "Fader.h"		//出現・消失の進み具合

//=============================================
// 基本の処理
//=============================================

//フェードを進める(毎フレーム呼ぶ)
// _deltaTime ... 経過時間(秒)
void Fader::Update(float _deltaTime)
{
	if (!IsFading()) { return; }

	m_elapsed += _deltaTime;

	float rate = 1.0f;
	if (m_duration > 0.0f)
	{
		rate = std::clamp(m_elapsed / m_duration, 0.0f, 1.0f);
	}

	// 加速(最初ゆっくり → だんだん速く)
	m_progress = rate * rate;

	if (rate >= 1.0f)
	{
		if (m_state == FadeState::FadingIn)
		{
			m_state = FadeState::Visible;
		}
		else
		{
			m_state = FadeState::Hidden;
		}
	}
}

//=============================================
// 取得
//=============================================

//ディゾルブの値を返す
//戻り値 ... 0 = 完全に表示, 1 = 完全に消失
float Fader::GetDissolve() const
{
	switch (m_state)
	{
	case FadeState::FadingIn:  return 1.0f - m_progress;
	case FadeState::FadingOut: return m_progress;
	case FadeState::Hidden:    return 1.0f;
	default:                   return 0.0f;	// Visible
	}
}

//=============================================
// その他の処理
//=============================================

//フェードを始める
//逆向きのフェード中なら、今の見た目を保ったまま向きだけ変える
// _next ... FadingIn か FadingOut
void Fader::Start(FadeState _next)
{
	if (IsFading())
	{
		// FadingIn: d = 1 - r²  /  FadingOut: d = r²
		float d = GetDissolve();
		float r = 0.0f;
		if (_next == FadeState::FadingOut)
		{
			r = std::sqrt(d);
		}
		else
		{
			r = std::sqrt(1.0f - d);
		}

		m_elapsed = r * m_duration;
		m_progress = r * r;
	}
	else
	{
		m_elapsed = 0.0f;
		m_progress = 0.0f;
	}

	m_state = _next;
}
