// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "ayu_ui_settings.h"

#include <utility>

namespace AyuUiSettings {

QString monoFont;
double wideMultiplier = 1.0;
bool materialSwitches;
int avatarCorners = kMaxAvatarCorners;
bool classicDesign = false;
bool glass = false;
int glassOpacity = 100;
PanelPainter panelPainter;
std::function<void(QWidget*)> layerCapture;
std::function<void(QWidget*, double)> layerShade;

void setMonoFont(QString newFont) {
	monoFont = std::move(newFont);
}

QString getMonoFont() {
	return monoFont;
}

void setWideMultiplier(double val) {
	wideMultiplier = val;
}

bool isWideMultiplied() {
	return abs(wideMultiplier - 1.0) > 0.01;
}

int getWideMultiplied(int width, double mult) {
	if (!isWideMultiplied()) {
		return width;
	}
	const auto res = width * (wideMultiplier * mult);
	return std::max(width, static_cast<int>(std::round(res)));
}

void setMaterialSwitches(bool val) {
	materialSwitches = val;
}

bool isMaterialSwitches() {
	return materialSwitches;
}

void setAvatarCorners(int val) {
	avatarCorners = val;
}

int getAvatarCorners() {
	return avatarCorners;
}

void setClassicDesign(bool val) {
	classicDesign = val;
}

bool isClassicDesign() {
	return classicDesign;
}

void setGlass(bool enabled, int opacity) {
	glass = enabled;
	glassOpacity = opacity;
}

bool isGlass() {
	return glass && !classicDesign;
}

int getGlassOpacity() {
	return glassOpacity;
}

void setPanelPainter(PanelPainter painter) {
	panelPainter = std::move(painter);
}

bool paintPanel(
		QPainter &p,
		QWidget *widget,
		QRect rect,
		int radius,
		QColor color) {
	return panelPainter && panelPainter(p, widget, rect, radius, color);
}

void setLayerCapture(std::function<void(QWidget*)> capture) {
	layerCapture = std::move(capture);
}

void captureLayer(QWidget *widget) {
	if (layerCapture) {
		layerCapture(widget);
	}
}

void setLayerShade(std::function<void(QWidget*, double)> shade) {
	layerShade = std::move(shade);
}

void shadeLayer(QWidget *widget, double opacity) {
	if (layerShade) {
		layerShade(widget, opacity);
	}
}

}
