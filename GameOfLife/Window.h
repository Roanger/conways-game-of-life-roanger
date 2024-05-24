#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
#include <vector>
#include "play.xpm"
#include "pause.xpm"
#include "next.xpm"
#include "trash.xpm"
#include "SettingsDialog.h"

class Window :
	public wxFrame
{
private:

	int _generationCount;

	int _livingCellCount;

	bool _isRunning;

	std::vector<std::vector<bool>> _gameBoard;

	std::vector<std::vector<bool>> _sandbox;

	std::vector<std::vector<int>> _neighbors;

	wxMenu* _viewMenu;

	wxMenuItem* _showNeighborCountItem;

	wxMenuBar* _menuBar;

	wxMenu* _optionsMenu;

	wxStatusBar* _statusBar;

	wxToolBar* _toolbar;

	wxTimer* _timer;

	wxBoxSizer* _sizer;

	DrawingPanel* _drawingPanel;

	SettingsDialog* _settingsDialog;

	Settings gameSettings;

	void UpdateStatusText();//method for status

	void initializeGrid();

public:

	Window();

	~Window();

	void OnTimer(wxTimerEvent& _event);

	void OnSizeChange(wxSizeEvent& _event);

	void OnPlay(wxCommandEvent& _event);

	void OnPause(wxCommandEvent& _event);

	void OnNext(wxCommandEvent& _event);

	void OnTrash(wxCommandEvent& _event);

	void OnMenuOption(wxCommandEvent& event);

	void OnShowNeighborCount(wxCommandEvent& event);

	int CountNeighbors(int _row, int _col);

	void NextGeneration();

	wxDECLARE_EVENT_TABLE();
};
