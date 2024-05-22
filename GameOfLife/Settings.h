#pragma once
#include "wx/wx.h"

struct Settings {
	int _gridSize = 40;

	int _timerInt = 40;

	unsigned int LivingRed = 128;

	unsigned int LivingGreen = 128;

	unsigned int LivingBlue = 128;

	unsigned int LivingAlpha = 255;

	// Dead cell color
	unsigned int DeadRed = 255;

	unsigned int DeadGreen = 255;

	unsigned int DeadBlue = 255;

	unsigned int DeadAlpha = 255;

	wxColor GetLivingColor()
	{
		wxColor color(LivingRed, LivingGreen, LivingBlue, LivingAlpha);

		return color;
	}
	wxColor GetDeadColor()
	{
		wxColor color(DeadRed, DeadGreen, DeadBlue, DeadAlpha);

		return color;
	}

	void SetLivingColor(wxColor livingcolor)
	{
		LivingRed = livingcolor.GetRed();

		LivingGreen = livingcolor.GetGreen();

		LivingBlue = livingcolor.GetBlue();

		LivingAlpha = livingcolor.GetAlpha();
	}

	void SetDeadColor(wxColor deadcolor)
	{
		DeadRed = deadcolor.GetRed();

		DeadGreen = deadcolor.GetGreen();

		DeadBlue = deadcolor.GetBlue();

		DeadAlpha = deadcolor.GetAlpha();
	}
};