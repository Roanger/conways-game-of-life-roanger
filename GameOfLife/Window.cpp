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

void Window::OnPlay(wxCommandEvent& event)
{
}

void Window::OnPause(wxCommandEvent& event)
{
}

void Window::OnNext(wxCommandEvent& event)
{
}

void Window::OnTrash(wxCommandEvent& event)
{
}

Window::~Window()
{
}