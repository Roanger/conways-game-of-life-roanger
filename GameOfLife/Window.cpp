#include "Window.h"
#include "DrawingPanel.h"

wxBEGIN_EVENT_TABLE(Window, wxFrame)
EVT_SIZE(Window::OnSizeChange)
EVT_MENU(10001, Window::OnPlay)
EVT_MENU(10002, Window::OnPause)
EVT_MENU(10003, Window::OnNext)
EVT_MENU(10004, Window::OnTrash)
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

	UpdateStatusText();

	_toolbar->Realize();

	wxBoxSizer* _sizer = new wxBoxSizer(wxVERTICAL);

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
		SetSize(_event.GetSize());//calling this with _drawingpanel-> still breaks my game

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
}

void Window::OnPause(wxCommandEvent& _event)
{
}

void Window::OnNext(wxCommandEvent& _event)
{
	CountNeighbors(0, 0);
}

void Window::OnTrash(wxCommandEvent& _event)
{
}


int Window::CountNeighbors( int _row, int _col)
{
	int count = 0;//This was shown in the lecture

	// Check neighbors within the specified range
	for (int i = -1; i < 2; i++)
	{
		for (int j = -1; j < 2; j++)
		{
			int cellA = _row + i;
			int cellB = _col + j;
			// dont count the cell itself
			if (i == _row && j == _col)
				continue;

			if (cellA == -1 || cellB == -1) { continue; }

			if (cellA >= _gridSize || cellB >= _gridSize) { continue; }
			{
				if (_gameBoard[cellA][cellB])
					count++;
			}
		}
	}

	return count;

	
}

Window::~Window()
{
}