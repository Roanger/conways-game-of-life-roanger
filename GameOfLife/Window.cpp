#include "Window.h"
#include "DrawingPanel.h"

wxBEGIN_EVENT_TABLE(Window, wxFrame)
EVT_SIZE(Window::OnSizeChange)
EVT_MENU(10001, Window::OnPlay)
EVT_MENU(10002, Window::OnPause)
EVT_MENU(10003, Window::OnNext)
EVT_MENU(10004, Window::OnTrash)
EVT_TIMER(10001, Window::OnTimer)
wxEND_EVENT_TABLE()

//set window size back to 200 x 200 for 1.8
Window::Window() : wxFrame(nullptr, wxID_ANY, "Game of Life!", wxPoint(0, 0), wxSize(600, 600))
{
	_toolbar = CreateToolBar();

	wxBitmap playIcon(play_xpm);

	_toolbar->AddTool(10001, wxT("Play"), playIcon, wxT("Start Game"));

	wxBitmap pauseIcon(pause_xpm);

	_toolbar->AddTool(10002, wxT("Pause"), pauseIcon, wxT("Pause Game"));

	wxBitmap nextIcon(next_xpm);

	_toolbar->AddTool(10003, wxT("Next"), nextIcon, wxT("Next generation"));

	wxBitmap trashIcon(trash_xpm);

	_toolbar->AddTool(10004, wxT("Trash"), trashIcon, wxT("Clear the grid"));

	_statusBar = CreateStatusBar();//create status bar

	_statusBar->SetFieldsCount(2);

	_timer = new wxTimer(this, 10001);

	_timer->Start(_timerInt);

	UpdateStatusText();

	_toolbar->Realize();

	_sizer = new wxBoxSizer(wxVERTICAL);

	_drawingPanel = new DrawingPanel(this, wxSize(), _gameBoard);//omg _gameboard in here was my issue.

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
	_gameBoard.resize(_gridSize);

	for (auto& row : _gameBoard)
	{
		row.resize(_gridSize);
	}
}

void Window::UpdateStatusText()
{
	wxString generationText = wxString::Format("Generations: %d", _generationCount);

	wxString livingCellText = wxString::Format("Living Cells: %d", _livingCellCount);

	_statusBar->SetStatusText(generationText, 0); //setting text

	_statusBar->SetStatusText(livingCellText, 1);
}

void Window::OnPlay(wxCommandEvent& _event)
{
	_isRunning = true;
	_timer->Start(_timerInt);
}

void Window::OnPause(wxCommandEvent& _event)
{
	_isRunning = false;
}

void Window::OnTimer(wxTimerEvent& _event)
{
	if (_isRunning)
	{
		NextGeneration();

		_generationCount++;//increment the generation

		UpdateStatusText();
		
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

	wxString statusText = wxString::Format("Living Cells: %d", _livingCellCount);// Update status bar text
	_statusBar->SetStatusText(statusText, 1);
	wxString _generationText = wxString::Format("Generations: %d", _generationCount);
	_statusBar->SetStatusText(_generationText, 0);
	Refresh();
}

int Window::CountNeighbors(int _row, int _col)
{
	int count = 0;//This was shown in the lecture but it wasnt working quite right for me.

	for (int i = _row - 1; i <= _row + 1; i++)// Check neighbors within the specified range
	{
		for (int j = _col - 1; j <= _col + 1; j++)
		{
			if (i == _row && j == _col)// Skip the cell itself
				continue;

			if (i >= 0 && i < _gridSize && j >= 0 && j < _gridSize)
			{
				if (_gameBoard[i][j])
					count++;
			}
		}
	}
	

	return count;
}

void Window::NextGeneration()
{
	int Row = _gameBoard.size();

	int Col = _gameBoard[0].size();

	_sandbox.resize(Row, std::vector<bool>(Col, false));// Resize the sandbox to match the game board

	int livingCells = 0; // Counter for living cells

	for (int row = 0; row < Row; row++)
	{
		for (int col = 0; col < Col; col++)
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
	_gameBoard.swap(_sandbox);// Move data from sandbox back to game board

	wxString statusText = wxString::Format("Living Cells: %d", livingCells);// Update status bar text with livingCells count
	_statusBar->SetStatusText(statusText, 1);

	Refresh();
}

Window::~Window()
{
}