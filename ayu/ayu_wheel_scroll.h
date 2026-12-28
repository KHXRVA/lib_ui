// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

#include "base/weak_ptr.h"
#include "ui/effects/animations.h"

class QWheelEvent;

namespace Ui {

class WheelScroll final : public base::has_weak_ptr {
public:
	WheelScroll(
		Fn<int()> position,
		Fn<int()> maximum,
		Fn<void(int)> apply);

	[[nodiscard]] static bool Allowed(not_null<QWheelEvent*> e);

	bool scrollBy(float64 delta);
	void stop();

private:
	bool step(crl::time now);

	const Fn<int()> _position;
	const Fn<int()> _maximum;
	const Fn<void(int)> _apply;

	Animations::Basic _animation;
	crl::time _last = 0;
	float64 _exact = 0.;
	float64 _target = 0.;
	int _applied = 0;
	int _limit = 0;

};

} // namespace Ui
