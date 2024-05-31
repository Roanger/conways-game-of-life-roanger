#include "Window.h"

wxBEGIN_EVENT_TABLE(Window, wxFrame)
EVT_SIZE(Window::OnSizeChange)
EVT_MENU(10001, Window::OnPlay)
EVT_MENU(10002, Window::OnPause)
EVT_MENU(10003, Window::OnNext)
EVT_MENU(10004, Window::OnTrash)
EVT_TIMER(10001, Window::OnTimer)
EVT_MENU(10100, Window::OnMenuOption)
EVT_MENU(10200, Window::OnShowNeighborCount)
EVT_MENU(10300, Window::OnRandomize)
EVT_MENU(10400, Window::OnRandomizeSeed)
EVT_MENU(10500, Window::OnFinite)
EVT_MENU(10600, Window::OnToroidal)
EVT_MENU(10800, Window::OnReset)
EVT_MENU(10900, Window::OnShowGrid10)
EVT_MENU(10901, Window::OnShowGrid)
EVT_MENU(wxID_NEW, Window::OnNew)
EVT_MENU(wxID_OPEN, Window::OnOpen)
EVT_MENU(wxID_SAVE, Window::OnSave)
EVT_MENU(10700, Window::OnImport)
EVT_MENU(wxID_SAVEAS, Window::OnSave_As)
EVT_MENU(wxID_EXIT, Window::OnExit)
wxEND_EVENT_TABLE()

Window::Window() : wxFrame(nullptr, wxID_ANY, "Game of Life!", wxPoint(0, 0), wxSize(700, 700))
{
	gameSettings.LoadSettings("settings.bin");

	_menuBar = new wxMenuBar;

	_fileMenu = new wxMenu;
	_fileMenu->Append(wxID_NEW);
	_fileMenu->Append(wxID_OPEN);
	_Import = new wxMenuItem(_fileMenu, 10700, "Import", "", wxITEM_NORMAL);
	_fileMenu->Append(_Import);
	_fileMenu->Append(wxID_SAVE);
	_fileMenu->Append(wxID_SAVEAS);
	_fileMenu->Append(wxID_EXIT);

	_optionsMenu = new wxMenu;
	_optionsMenu->Append(10100, "Settings");

	_viewMenu = new wxMenu;
	_showNeighborCountItem = new wxMenuItem(_viewMenu, 10200, "Show Neighbor Count", "", wxITEM_CHECK);
	_showNeighborCountItem->SetCheckable(true);

	_finite = new wxMenuItem(_viewMenu, 10500, "Finite", "", wxITEM_CHECK);
	_finite->SetCheckable(true);
	_toroidal = new wxMenuItem(_viewMenu, 10600, "Toroidal", "", wxITEM_CHECK);
	_toroidal->SetCheckable(true);
	_reset = new wxMenuItem(_viewMenu, 10800, "Reset to Defaults", "", wxITEM_CHECK);
	_reset->SetCheckable(true);
	_showGrid10 = new wxMenuItem(_viewMenu, 10900, "Show Grid 10x10", "", wxITEM_CHECK);
	_showGrid10->SetCheckable(true);
	_showGrid = new wxMenuItem(_viewMenu, 10901, "Show Grid", "", wxITEM_CHECK);
	_showGrid->SetCheckable(true);
	_viewMenu->Append(_showNeighborCountItem);
	_viewMenu->Append(_showGrid);
	_viewMenu->Append(_showGrid10);
	_viewMenu->Append(_finite);
	_viewMenu->Append(_toroidal);
	_viewMenu->Append(_reset);
	
	_showNeighborCountItem->Check(true);

	_randomizeMenu = new wxMenu;
	_randomGrid = new wxMenuItem(_randomizeMenu, 10300, "Randomize Grid (Time)", "", wxITEM_NORMAL);
	_randomGrid->SetCheckable(true);
	_randomizeMenu->Append(_randomGrid);
	_randomGridSeed = new wxMenuItem(_randomizeMenu, 10400, "Randomize Grid with Seed", "", wxITEM_CHECK);
	_randomGridSeed->SetCheckable(true);
	_randomizeMenu->Append(_randomGridSeed);

	SetMenuBar(_menuBar);
	_menuBar->Append(_fileMenu, "File");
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

	RefreshMenuItems();

	this->Layout();
}
void Window::OnNew(wxCommandEvent& _event)
{
	for (int row = 0; row < _gameBoard.size(); row++)
	{
		for (int col = 0; col < _gameBoard[0].size(); col++)
		{
			_gameBoard[row][col] = false;
		}
	}
	_livingCellCount = 0;// Reset living cell count and generation count
	_generationCount = 0;

	savedFileName.clear();

	NextGeneration();

	_event.Skip();
}

void Window::OnOpen(wxCommandEvent& _event)
{
	wxFileDialog _filedialog(this, "Open Game of life file", wxEmptyString, wxEmptyString, "Game of Life files (*.cells)  | *.cells", wxFD_OPEN);
	if (_filedialog.ShowModal() == wxID_CANCEL)
	{
		return;
	}
	std::ifstream _filestream((std::string)_filedialog.GetPath());
	if (!_filestream.is_open())
		return;

	std::string _buffer;
	std::vector<std::vector<bool>> newGameBoard;

	while (std::getline(_filestream, _buffer))
	{
		std::vector<bool> row;
		for (char c : _buffer)
			row.push_back(c == '*');
		newGameBoard.push_back(row);
	}

	_gameBoard = std::move(newGameBoard);

	_filestream.close();

	initializeGrid();
	Refresh();
	_event.Skip();
}

void Window::OnImport(wxCommandEvent& _event)
{
	wxFileDialog _filedialog(this, "Open Game of Life file", wxEmptyString, wxEmptyString, "Game of Life files (*.cells)|*.cells", wxFD_OPEN);
	if (_filedialog.ShowModal() == wxID_CANCEL)
	{
		return;
	}

	_gameBoard.resize(_buffer.size());
	_neighbors.resize(_buffer.size());

	std::ifstream _filestream((std::string)_filedialog.GetPath());
	if (!_filestream.is_open())
		return;

	std::string _buffer;
	std::vector<std::vector<bool>> newGameBoard;

	while (std::getline(_filestream, _buffer))
	{
		std::vector<bool> row;
		for (char c : _buffer)
			row.push_back(c == '*');
		newGameBoard.push_back(row);
	}
	int patternWidth = newGameBoard[0].size();
	int patternHeight = newGameBoard.size();

	int horizontalOffset = (gameSettings._gridSize - patternWidth) / 2;
	int verticalOffset = (gameSettings._gridSize - patternHeight) / 2;

	if (patternWidth > gameSettings._gridSize)
		gameSettings._gridSize = patternWidth;
	if (patternHeight > gameSettings._gridSize)
		gameSettings._gridSize = patternHeight;

	_gameBoard = std::move(newGameBoard);
	_filestream.close();

	initializeGrid();
	Refresh();
	_event.Skip();
}

void Window::OnSave(wxCommandEvent& _event)
{
	std::string savedFileName;

	if (savedFileName.empty())
	{
		wxFileDialog _savedialog(this, "Save Game of life file", wxEmptyString, wxEmptyString, "Game of Life files (*.cells) | *.cells", wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
		if (_savedialog.ShowModal() == wxID_CANCEL)
			return;

		savedFileName = (std::string)_savedialog.GetPath();
	}
	std::ofstream _filestream(savedFileName);
	if (_filestream.is_open())
	{
		for (int i = 0; i < _gameBoard.size(); i++)
		{
			for (int j = 0; j < _gameBoard[i].size(); j++)
			{
				if (_gameBoard[i][j])
					_filestream << "*";
				else
					_filestream << ".";
			}
			_filestream << "\n";
		}
		_filestream.close();
	}

	Refresh();
	_event.Skip();
}

void Window::OnSave_As(wxCommandEvent& _event)
{
	wxFileDialog _savedialog(this, "Save Game of life file", wxEmptyString, wxEmptyString, "Game of Life files (*.cells)  | *.cells", wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
	if (_savedialog.ShowModal() == wxID_CANCEL)
	{
		return;
	}
	std::ofstream _filestream;
	_filestream.open((std::string)_savedialog.GetPath());
	if (_filestream.is_open())
	{
		for (int i = 0; i < _gameBoard.size(); i++)
		{
			for (int j = 0; j < _gameBoard[i].size(); j++)
			{
				if (_gameBoard[i][j])
				{
					_filestream << "*";
				}
				else
				{
					_filestream << ".";
				}
			}
			_filestream << "\n";
		}
		_filestream.close();
	}

	Refresh();
	_event.Skip();
}

void Window::OnExit(wxCommandEvent& _event)
{
	Close();
	_event.Skip();
}

void Window::OnSizeChange(wxSizeEvent& _event)
{
	if (_drawingPanel)
	{
		_drawingPanel->SetSize(_event.GetSize());

		Refresh();
	}
	_event.Skip();
}

void Window::OnShowGrid(wxCommandEvent& _event)
{
	if (_grid)
	{
		gameSettings._showgrid = true;
	}
	else
	{
		gameSettings.ShowGrid();
	}
	if (_showGrid)
		_showGrid->Check(gameSettings._showgrid);

	Refresh();
	_event.Skip();
}

void Window::OnShowGrid10(wxCommandEvent& _event)
{
	if (_isChecked_)
	{
		gameSettings._showgrid10 = true;
	}
	else
	{
		gameSettings.ShowGrid10();
	}
	if (_showGrid10)
		_showGrid10->Check(gameSettings._showgrid10);

	Refresh();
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
	Refresh();
}

void Window::UpdateStatusText()
{
	wxString generationText = wxString::Format("Generations: %d", _generationCount);

	wxString livingCellText = wxString::Format("Living Cells: %d", _livingCellCount);

	wxString GameofLifeText = wxString::Format("Game of Life ");

	_statusBar->SetStatusText(generationText, 2);

	_statusBar->SetStatusText(livingCellText, 1);

	_statusBar->SetStatusText(GameofLifeText, 0);
}

void Window::OnPlay(wxCommandEvent& _event)
{
	_isRunning = true;
	_timer->Start(gameSettings._timerInt);
	_event.Skip();
}

void Window::OnPause(wxCommandEvent& _event)
{
	_isRunning = false;
	_timer->Stop();
	_event.Skip();
}

void Window::OnTimer(wxTimerEvent& _event)
{
	if (_isRunning)
	{
		NextGeneration();

		_generationCount++;

		Refresh();
	}
	_event.Skip();
}

void Window::OnNext(wxCommandEvent& _event)
{
	NextGeneration();

	Refresh();

	_event.Skip();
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
	NextGeneration();
	_timer->Stop();
	Refresh();

	_event.Skip();
}

void Window::OnReset(wxCommandEvent& _event)
{
	gameSettings.ResettoDefaults();
	_gameBoard.resize(gameSettings._gridSize);
	_neighbors.resize(gameSettings._gridSize);
	NextGeneration();
	Refresh();
	_event.Skip();
}

void Window::OnMenuOption(wxCommandEvent& _event)
{
	_settingsDialog = new SettingsDialog(this, &gameSettings);

	_settingsDialog->ShowModal();

	_settingsDialog->Destroy();

	Refresh();

	_event.Skip();
}

void Window::RefreshMenuItems()
{
	_finite->Check(gameSettings._isinfinite);
	_toroidal->Check(!gameSettings._isinfinite);
}

void Window::OnShowNeighborCount(wxCommandEvent& _event)
{
	if (_isChecked)
	{
		gameSettings._showNeighborCount = true;
	}
	else
	{
		gameSettings.ToggleNeighborCount();
	}

	Refresh();

	if (_showNeighborCountItem)
		_showNeighborCountItem->Check(gameSettings._showNeighborCount);

	Refresh();
	_event.Skip();
}

void Window::OnRandomize(wxCommandEvent& _event)
{
	_randomGridSeed->Check(false);
	_drawingPanel->Randomize();
}

void Window::OnRandomizeSeed(wxCommandEvent& _event)
{
	wxString prompt = "Enter a seed value:";
	wxString caption = "Randomize Grid with Seed";

	if (wxGetNumberFromUser(prompt, caption, "Seed Number", 0, 0, LONG_MAX, this, wxDefaultPosition))
	{
		_randomGrid->Check(false);
		srand(static_cast<unsigned int>(gameSettings.mseed));

		_drawingPanel->Randomize();
	}
	_event.Skip();
}

void Window::OnFinite(wxCommandEvent& _event)
{
	//gameSettings._isinfinite = false;
	gameSettings.Finite();
	RefreshMenuItems();
	_event.Skip();
}

void Window::OnToroidal(wxCommandEvent& _event)
{
	//gameSettings._isinfinite = true;
	gameSettings.Toroidal();
	RefreshMenuItems();
	_event.Skip();
}

int Window::CountNeighbors(int _row, int _col)
{
	int count = 0;

	for (int i = -1; i <= 1; i++)
	{
		for (int j = -1; j <= 1; j++)
		{
			if (i == 0 && j == 0)
				continue;

			int _neighborRow = _row + i;
			int _neighborCol = _col + j;

			if (!gameSettings._isinfinite)
			{
				_neighborRow = (_neighborRow + gameSettings._gridSize) % gameSettings._gridSize;
				_neighborCol = (_neighborCol + gameSettings._gridSize) % gameSettings._gridSize;
			}

			if (_neighborRow >= 0 && _neighborRow < gameSettings._gridSize &&
				_neighborCol >= 0 && _neighborCol < gameSettings._gridSize)
			{
				if (_gameBoard[_neighborRow][_neighborCol])
					count++;
			}
		}
	}

	return count;
}

void Window::CalculateNeighbors()
{
	for (int i = 0; i < _gameBoard.size(); i++)
	{
		for (int j = 0; j < _gameBoard[0].size(); j++)
		{
			int neighbors = CountNeighbors(i, j);
			_neighbors[i][j] = neighbors;
			Refresh();
		}
	}
}
void Window::CalculateLivingCells()
{
	int _livingCellCount = 0;
	for (int i = 0; i < _gameBoard.size(); i++)
	{
		for (int j = 0; j < _gameBoard[0].size(); j++)
		{
			
			if (_gameBoard[i][j]) 
			{
				_livingCellCount++;
			}
			Refresh();
			
		}
	}
}
//wxString statusText = wxString::Format("Living Cells: %d", livingCells);// Update status bar text with livingCells count
//_statusBar->SetStatusText(statusText, 1);

void Window::RefreshWindow()
{
	CalculateNeighbors();
	CalculateLivingCells();
	//UpdateStatusText();
	Refresh();
}

void Window::NextGeneration()
{
	int _Row = _gameBoard.size();

	int _Col = _gameBoard[0].size();

	for (int i = 0; i < _Row; i++)
	{
		for (int j = 0; j < _Col; j++)
		{
			_sandbox[i][j] = false;
		}
	}
	int _livingCellCount = 0; // Counter for living cells

	for (int i = 0; i < _Row; i++)
	{
		for (int j = 0; j < _Col; j++)
		{
			int neighbors = CountNeighbors(i, j);

			if (_gameBoard[i][j])
			{
				// Living cell rules
				if (neighbors < 2 || neighbors > 3)
					_sandbox[i][j] = false; // Dies
				else
					_sandbox[i][j] = true; // Survives
			}
			else
			{
				// Dead cell rules
				if (neighbors == 3)
					_sandbox[i][j] = true; // Becomes alive
			}
			if (_sandbox[i][j])
				_livingCellCount++;
		}
	}
	//_gameBoard.swap(_sandbox);
	std::swap(_sandbox, _gameBoard);

	/*for (int i = 0; i < _Row; i++)
	{
		for (int j = 0; j < _Col; j++)
		{
			int neighbors = CountNeighbors(i, j);
			_neighbors[i][j] = neighbors;
			Refresh();
		}
	}*/
	CalculateNeighbors();
	

	UpdateStatusText();
	wxString statusText = wxString::Format("Living Cells: %d", _livingCellCount);// Update status bar text with livingCells count
	_statusBar->SetStatusText(statusText, 1);

	Refresh();
}

Window::~Window()
{
	delete _timer;
}