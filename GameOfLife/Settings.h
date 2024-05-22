#pragma once
#include "wx/wx.h"

struct Settings {
	int _gridSize = 50;

	int _timerInt = 50;

	int LivingCells;

	int DeadCells;

	unsigned int Red = 128;

	unsigned int Green = 128;

	unsigned int Blue = 128;

	unsigned int Alpha = 255;

	void SetColor(wxColor color)
	{
		Red = color.GetRed();

		Green = color.GetGreen();

		Blue = color.GetBlue();

		Alpha = color.GetAlpha();
	}

	wxColor GetColor()
	{
		wxColor color(Red,Green,Blue,Alpha);

		return color;
	}

	void SetLivingColor(wxColor livingcolor)
	{
		Red = livingcolor.GetRed();

		Green = livingcolor.GetGreen();

		Blue = livingcolor.GetBlue();

		Alpha = livingcolor.GetAlpha();
	}

	void SetDeadColor(wxColor deadcolor)
	{
		Red = deadcolor.GetRed();

		Green = deadcolor.GetGreen();

		Blue = deadcolor.GetBlue();

		Alpha = deadcolor.GetAlpha();
	}


};