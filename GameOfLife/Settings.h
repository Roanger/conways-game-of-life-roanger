#pragma once
#include <wx/wx.h>
#include <fstream>

struct Settings {
	int _gridSize = 50;

	int _timerInt = 40;

	int mseed;

	bool _showgrid = true;

	bool _showgrid10 = true;

	bool _isinfinite = false;

	bool _showNeighborCount = false;

	std::vector<std::vector<int>> neighborCounts;

	unsigned int LivingRed = 128;

	unsigned int LivingGreen = 128;

	unsigned int LivingBlue = 128;

	unsigned int LivingAlpha = 255;

	//Grid color
	unsigned int GridRed = 100;

	unsigned int GridGreen = 100;

	unsigned int GridBlue = 100;

	unsigned int GridAlpha = 255;

	// Dead cell color
	unsigned int DeadRed = 255;

	unsigned int DeadGreen = 255;

	unsigned int DeadBlue = 255;

	unsigned int DeadAlpha = 255;

	void ResettoDefaults()
	{
		int _gridSize = 50;
		int _timerInt = 40;
		_showgrid = true;
		_isinfinite = true;
		_showgrid = true;
		_showNeighborCount = false;
		LivingRed = 128;
		LivingGreen = 128;
		LivingBlue = 128;
		LivingAlpha = 255;
		GridRed = 100;
		GridGreen = 100;
		GridBlue = 100;
		GridAlpha = 255;
		DeadRed = 255;
		DeadGreen = 255;
		DeadBlue = 255;
		DeadAlpha = 255;
		SaveSettings("settings.bin");
	}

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

	wxColor GetGridColor()
	{
		wxColor color(GridRed, GridGreen, GridBlue, GridAlpha);

		return color;
	}
	void ShowGrid()
	{
		_showgrid = !_showgrid;
	}

	void ShowGrid10() 
	{
		_showgrid10 = !_showgrid10;
	}

	void ToggleNeighborCount()
	{
		_showNeighborCount = !_showNeighborCount;
	}

	void Finite()
	{
		_isinfinite = false;
	}

	void Toroidal()
	{
		_isinfinite = true;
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

	void SetGridColor(wxColor gridcolor)
	{
		GridRed = gridcolor.GetRed();

		GridGreen = gridcolor.GetGreen();

		GridBlue = gridcolor.GetBlue();

		GridAlpha = gridcolor.GetAlpha();
	}

	// Save settings to a binary file
	void SaveSettings(const std::string& filename) const {
		std::ofstream file(filename, std::ios::out | std::ios::binary);
		if (file.is_open()) {
			file.write(reinterpret_cast<const char*>(this), sizeof(Settings));
			file.close();
		}
	}

	// Load settings from a binary file
	void LoadSettings(const std::string& filename) {
		std::ifstream file(filename, std::ios::binary | std::ios::in);
		if (file.is_open()) {
			file.read(reinterpret_cast<char*>(this), sizeof(Settings));
			file.close();
		}
	}
};