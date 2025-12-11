#pragma once
#include <wx/wx.h>
#include <wx/numdlg.h>
#include <wx/filedlg.h>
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

	bool _grid = false;

	bool _isChecked = false;

	bool _isChecked_ = false;

	std::string savedFileName;

	std::string _buffer;

	std::vector<std::vector<bool>> _gameBoard;

	std::vector<std::vector<bool>> _sandbox;

	std::vector<std::vector<int>> _neighbors;

	wxMenu* _fileMenu;

	wxMenu* _viewMenu;

	wxMenu* _randomizeMenu;

	wxMenuItem* _showGrid;

	wxMenuItem* _showGrid10;

	wxMenuItem* _reset;

	wxMenuItem* _Import;

	wxMenuItem* _New;

	wxMenuItem* _Open;

	wxMenuItem* _Save;

	wxMenuItem* _Save_As;

	wxMenuItem* _Exit;

	wxMenuItem* _finite;

	wxMenuItem* _toroidal;

	wxMenuItem* _showNeighborCountItem;

	wxMenuItem* _randomGrid;

	wxMenuItem* _randomGridSeed;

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

	void OnNew(wxCommandEvent& _event);

	void OnOpen(wxCommandEvent& _event);

	void OnImport(wxCommandEvent& _event);

	void OnSave(wxCommandEvent& _event);

	void OnSave_As(wxCommandEvent& _event);

	void OnExit(wxCommandEvent& _event);

	void OnTimer(wxTimerEvent& _event);

	void OnSizeChange(wxSizeEvent& _event);

	void OnShowGrid(wxCommandEvent& _event);

	void OnShowGrid10(wxCommandEvent& _event);

	void OnPlay(wxCommandEvent& _event);

	void OnPause(wxCommandEvent& _event);

	void OnNext(wxCommandEvent& _event);

	void OnTrash(wxCommandEvent& _event);

	void OnReset(wxCommandEvent& _event);

	void OnMenuOption(wxCommandEvent& _event);

	void RefreshMenuItems();

	void OnShowNeighborCount(wxCommandEvent& _event);

	void OnRandomize(wxCommandEvent& _event);

	void OnRandomizeSeed(wxCommandEvent& _event);

	void OnFinite(wxCommandEvent& _event);

	void OnToroidal(wxCommandEvent& _event);

	int CountNeighbors(int _row, int _col);

	void CalculateNeighbors();

	void CalculateLivingCells();

	void RefreshWindow();

	void NextGeneration();

	wxDECLARE_EVENT_TABLE();
};
