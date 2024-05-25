#include "Window.h"

wxBEGIN_EVENT_TABLE(Window, wxFrame)
EVT_SIZE(Window::OnSizeChange)
EVT_MENU(10001, Window::OnPlay)
EVT_MENU(10002, Window::OnPause)
EVT_MENU(10003, Window::OnNext)
EVT_MENU(10004, Window::OnTrash)
EVT_TIMER(10001, Window::OnTimer)
EVT_MENU(10100, Window::OnMenuOption)
EVT_MENU(10200,Window::OnShowNeighborCount)
EVT_MENU(10300,Window::OnRandomize)
EVT_MENU(10400,Window::OnRandomizeSeed)
wxEND_EVENT_TABLE()

//set window size back to 200 x 200 for 1.8
Window::Window() : wxFrame(nullptr, wxID_ANY, "Game of Life!", wxPoint(0, 0), wxSize(700, 700))
{
	gameSettings.LoadSettings("settings.bin");

	_menuBar = new wxMenuBar;

	_optionsMenu = new wxMenu;
	_optionsMenu->Append(10100, "Settings");

	_viewMenu = new wxMenu;
	_showNeighborCountItem = new wxMenuItem(_viewMenu, 10200, "Show Neighbor Count", "", wxITEM_CHECK);
	_showNeighborCountItem->SetCheckable(true);
	_viewMenu->Append(_showNeighborCountItem);

	_randomizeMenu = new wxMenu;
	_randomGrid = new wxMenuItem(_randomizeMenu, 10300, "Randomize Grid", "", wxITEM_CHECK);
	_randomGrid->SetCheckable(true);
	_randomizeMenu->Append(_randomGrid);
	_randomGridSeed = new wxMenuItem(_randomizeMenu, 10400, "Randomize Grid with Seed", "", wxITEM_CHECK);
	_randomGridSeed->SetCheckable(true);
	_randomizeMenu->Append(_randomGridSeed);

	

	SetMenuBar(_menuBar);
	_menuBar->Append(_viewMenu, "View");
	_menuBar->Append(_randomizeMenu, "Randomize");
	_menuBar->Append(_optionsMenu, "Options");
	
	

	_toolbar = CreateToolBar();
	wxBitmap playIcon(play_xpm);
	_toolbar->AddTool(10001, wxT("Play"), playIcon, wxT("Start Game"));
	_toolbar->SetToolBitmapSize(wxSize(16, 16));
	wxBitmap pauseIcon(pause_xpm);
	_toolbar->AddTool(10002, wxT("Pause"), pauseIcon, wxT("Pause Game"));
	wxBitmap nextIcon(next_xpm);
	_toolbar->AddTool(10003, wxT("Next"), nextIcon, wxT("Next generation"));
	wxBitmap trashIcon(trash_xpm);
	_toolbar->AddTool(10004, wxT("Trash"), trashIcon, wxT("Clear the grid"));

	_statusBar = CreateStatusBar();//create status bar
	_statusBar->SetFieldsCount(3);

	_timer = new wxTimer(this, 10001);
	_timer->Start(gameSettings._timerInt);

	UpdateStatusText();

	_toolbar->Realize();

	_sizer = new wxBoxSizer(wxVERTICAL);

	_drawingPanel = new DrawingPanel(this, wxSize(), &gameSettings, _gameBoard, _neighbors);//omg _gameboard in here was my issue.
	_sizer->Add(_drawingPanel, 1, wxEXPAND | wxALL);

	SetSizer(_sizer);

	initializeGrid();

	this->Layout();
}

void Window::OnSizeChange(wxSizeEvent& _event)
{
	if (_drawingPanel)
	{
		_drawingPanel->SetSize(_event.GetSize());//It works now!!!

		Refresh();
	}
	_event.Skip();
}

void Window::initializeGrid()//initialise the grid
{
	_gameBoard.resize(gameSettings._gridSize);
	_sandbox.resize(gameSettings._gridSize);
	_neighbors.resize(gameSettings._gridSize);
	for (auto& row : _gameBoard)
	{
		row.resize(gameSettings._gridSize);
	}

	for (auto& row : _sandbox)
	{
		row.resize(gameSettings._gridSize);
	}
	for (auto& row : _neighbors)
	{
		row.resize(gameSettings._gridSize);
	}
}



void Window::UpdateStatusText()
{
	wxString generationText = wxString::Format("Generations: %d", _generationCount);

	wxString livingCellText = wxString::Format("Living Cells: %d", _livingCellCount);

	wxString GameofLifeText = wxString::Format("Game of Life ");
	//_statusBar->SetStatusText(generationText + " \t" + livingCellText);
	_statusBar->SetStatusText(generationText, 2); //setting text

	_statusBar->SetStatusText(livingCellText, 1);

	_statusBar->SetStatusText(GameofLifeText, 0);
}

void Window::OnPlay(wxCommandEvent& _event)
{
	_isRunning = true;
	_timer->Start(gameSettings._timerInt);
}

void Window::OnPause(wxCommandEvent& _event)
{
	_isRunning = false;
	_timer->Stop();
}

void Window::OnTimer(wxTimerEvent& _event)
{
	if (_isRunning)
	{
		NextGeneration();

		_generationCount++;//increment the generation

		Refresh();
	}
}

void Window::OnNext(wxCommandEvent& _event)
{
	NextGeneration();

	Refresh();
}

void Window::OnTrash(wxCommandEvent& _event)
{
	// Clear the entire game board
	for (int row = 0; row < _gameBoard.size(); row++)
	{
		for (int col = 0; col < _gameBoard[0].size(); col++)
		{
			_gameBoard[row][col] = false;
		}
	}
	_livingCellCount = 0;// Reset living cell count and generation count
	_generationCount = 0;

	wxString _livingCellText = wxString::Format("Living Cells: %d", _livingCellCount);// Update status bar text
	_statusBar->SetStatusText(_livingCellText, 1);
	wxString _generationText = wxString::Format("Generations: %d", _generationCount);
	_statusBar->SetStatusText(_generationText, 2);

	_timer->Stop();
	Refresh();
}

void Window::OnMenuOption(wxCommandEvent& event)
{
	// Create an instance of the SettingsDialog
	_settingsDialog = new SettingsDialog(this, &gameSettings);

	// Show the dialog
	_settingsDialog->ShowModal();

	// Clean up the dialog
	_settingsDialog->Destroy();
}

void Window::OnShowNeighborCount(wxCommandEvent& event)
{
	gameSettings.ToggleNeighborCount();

	// Refresh the drawing panel to update the display
	Refresh();

	_showNeighborCountItem->Check(gameSettings._showNeighborCount);
}

void Window::OnRandomize(wxCommandEvent& _event)
{
	_drawingPanel->Randomize();
}

void Window::OnRandomizeSeed(wxCommandEvent& _event)
{
	long seedValue;
	wxString prompt = "Enter a seed value:";
	wxString caption = "Randomize Grid with Seed";

	if (wxGetNumberFromUser(prompt, caption, "Seed Number", 0, 0, LONG_MAX, this, wxDefaultPosition))
	{
		// Use seedValue as your random seed
		srand(static_cast<unsigned int>(gameSettings.mseed));

		_drawingPanel->Randomize();
	}
}










int Window::CountNeighbors(int _row, int _col)
{
	int count = 0;//This was shown in the lecture but it wasnt working quite right for me.

	for (int i = -1; i <= 1; i++)// Check neighbors within the specified range
	{
		for (int j = -1; j <= 1; j++)
		{
			if (i == 0 && j == 0)
				continue;
			if (i + _row >= 0 && i + _row < gameSettings._gridSize && j + _col >= 0 && j + _col < gameSettings._gridSize)
			{
				if (_gameBoard[i + _row][j + _col])
					count++;
			}
		}
	}

	return count;
}

void Window::NextGeneration()
{
	int _Row = _gameBoard.size();

	int _Col = _gameBoard[0].size();

	for (int row = 0; row < _Row; row++)
	{
		for (int col = 0; col < _Col; col++)
		{
			_sandbox[row][col] = false;
		}
	}
	int livingCells = 0; // Counter for living cells

	for (int row = 0; row < _Row; row++)
	{
		for (int col = 0; col < _Col; col++)
		{
			int neighbors = CountNeighbors(row, col);
			
			if (_gameBoard[row][col])
			{
				// Living cell rules
				if (neighbors < 2 || neighbors > 3)
					_sandbox[row][col] = false; // Dies
				else
					_sandbox[row][col] = true; // Survives
			}
			else
			{
				// Dead cell rules
				if (neighbors == 3)
					_sandbox[row][col] = true; // Becomes alive
			}

			if (_sandbox[row][col])
				livingCells++;
		}
	}
	//_gameBoard.swap(_sandbox);// Move data from sandbox back to game board
	std::swap(_sandbox, _gameBoard);

	for (int row = 0; row < _Row; row++)
	{
		for (int col = 0; col < _Col; col++)
		{
			int neighbors = CountNeighbors(row, col);
			_neighbors[row][col] = neighbors;
			//gameSettings.neighborCounts[row][col] = neighbors;
		}
	}

	UpdateStatusText();
	wxString statusText = wxString::Format("Living Cells: %d", livingCells);// Update status bar text with livingCells count
	_statusBar->SetStatusText(statusText, 1);

	Refresh();
}

Window::~Window()
{
}