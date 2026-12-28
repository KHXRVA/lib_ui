// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

#include "ayu/ayu_ui_settings.h"
#include "styles/palette.h"

namespace AyuUiSettings {

[[nodiscard]] inline bool IsPanelBase(const style::color &color) {
	const auto data = color.get();
	return !isClassicDesign()
		&& (data == st::windowBg.get()
			|| data == st::boxBg.get()
			|| data == st::contactsBg.get()
			|| data == st::boxSearchBg.get()
			|| data == st::menuBg.get()
			|| data == st::lightButtonBg.get()
			|| data == st::emojiPanBg.get());
}

} // namespace AyuUiSettings
