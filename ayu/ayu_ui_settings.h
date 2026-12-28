// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

#include <QtCore/QRect>
#include <QtGui/QColor>

#include <functional>

class QPainter;
class QWidget;

namespace AyuUiSettings {

inline constexpr int kMaxAvatarCorners = 23;

void setMonoFont(QString newFont);
QString getMonoFont();

void setWideMultiplier(double val);

bool isWideMultiplied();
int getWideMultiplied(int width, double mult);

void setMaterialSwitches(bool val);
bool isMaterialSwitches();

void setAvatarCorners(int val);
int getAvatarCorners();

void setClassicDesign(bool val);
bool isClassicDesign();

void setGlass(bool enabled, int opacity);
bool isGlass();
int getGlassOpacity();

using PanelPainter = std::function<bool(
	QPainter &p,
	QWidget *widget,
	QRect rect,
	int radius,
	QColor color)>;
void setPanelPainter(PanelPainter painter);
bool paintPanel(
	QPainter &p,
	QWidget *widget,
	QRect rect,
	int radius,
	QColor color);

void setLayerCapture(std::function<void(QWidget*)> capture);
void captureLayer(QWidget *widget);

void setLayerShade(std::function<void(QWidget*, double)> shade);
void shadeLayer(QWidget *widget, double opacity);

}
