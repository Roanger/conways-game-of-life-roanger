#pragma once
#include "wx/wx.h"
#include "Settings.h"

class Window;
class DrawingPanel :
	public wxPanel
{
private:

	void OnPaint(wxPaintEvent& _Paint);

	bool _IsAlive;

	int cellW;

	int cellH;

	int _solidLines;

	int _neighborCount;

	Window* window;

	Settings* settingsPtr;

	std::vector<std::vector<int>>& _neighbors;

	std::vector<std::vector<bool>>& _gameBoard;

public:

	DrawingPanel(wxWindow* window, wxSize size, Settings* settings, std::vector<std::vector<bool>>& gameBoardRef, std::vector<std::vector<int>>& _neighbors);

	~DrawingPanel();

	void SetSize(const wxSize& _size);

	void Randomize();

	void RndomizewithSeed();

	void setGridsize(int _newSize);

	explicit DrawingPanel(std::vector<std::vector<bool>>& gameBoardRef);

	void OnMouseUp(wxMouseEvent& _event);

	wxDECLARE_EVENT_TABLE();
};
