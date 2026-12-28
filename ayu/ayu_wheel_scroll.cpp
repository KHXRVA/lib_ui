// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "ayu/ayu_wheel_scroll.h"

#include "ayu/ayu_ui_settings.h"

#include <QtGui/QWheelEvent>

namespace Ui {
namespace {

constexpr auto kSmoothTau = 65.;
constexpr auto kMaxFrame = crl::time(48);
constexpr auto kSnapDistance = 0.6;

} // namespace

WheelScroll::WheelScroll(
	Fn<int()> position,
	Fn<int()> maximum,
	Fn<void(int)> apply)
: _position(std::move(position))
, _maximum(std::move(maximum))
, _apply(std::move(apply))
, _animation([=](crl::time now) { return step(now); }) {
}

bool WheelScroll::Allowed(not_null<QWheelEvent*> e) {
	return !AyuUiSettings::isClassicDesign()
		&& !anim::Disabled()
		&& (e->phase() == Qt::NoScrollPhase)
		&& e->pixelDelta().isNull()
		&& !(e->modifiers() & (Qt::ControlModifier | Qt::ShiftModifier));
}

bool WheelScroll::scrollBy(float64 delta) {
	const auto now = _position();
	const auto limit = _maximum();
	const auto shifted = (now != _applied) && (limit != _limit);
	const auto animating = _animation.animating()
		&& (now == _applied || shifted);
	if (animating && shifted) {
		const auto shift = now - _applied;
		_exact += shift;
		_target += shift;
		_applied = now;
	}
	_limit = limit;
	const auto from = animating ? _target : float64(now);
	const auto target = std::clamp(from + delta, 0., float64(_limit));
	if (!animating) {
		if (std::abs(target - now) < 1.) {
			return false;
		}
		_exact = now;
		_applied = now;
		_last = crl::now();
	}
	_target = target;
	if (!_animation.animating()) {
		_animation.start();
	}
	return true;
}

void WheelScroll::stop() {
	_animation.stop();
}

bool WheelScroll::step(crl::time now) {
	const auto elapsed = std::clamp(now - _last, crl::time(0), kMaxFrame);
	_last = now;
	const auto current = _position();
	const auto limit = _maximum();
	if (current != _applied) {
		if (limit == _limit) {
			return false;
		}
		const auto shift = current - _applied;
		_exact += shift;
		_target += shift;
		_applied = current;
	}
	_limit = limit;
	_target = std::clamp(_target, 0., float64(limit));
	_exact += (_target - _exact) * (1. - std::exp(-elapsed / kSmoothTau));
	const auto finished = std::abs(_target - _exact) < kSnapDistance;
	if (finished) {
		_exact = _target;
	}
	const auto next = int(base::SafeRound(_exact));
	if (next != current) {
		const auto weak = base::make_weak(this);
		_apply(next);
		if (!weak) {
			return false;
		}
		_applied = _position();
		if (_applied != next && _maximum() == limit) {
			return false;
		}
	}
	return !finished;
}

} // namespace Ui
