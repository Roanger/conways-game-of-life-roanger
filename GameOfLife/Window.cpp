#include "Window.h"
#include "DrawingPanel.h"

wxBEGIN_EVENT_TABLE(Window, wxFrame)
	EVT_SIZE(Window::OnSizeChange)
wxEND_EVENT_TABLE()

//set window size back to 200 x 200 for 1.8
Window::Window() : wxFrame(nullptr, wxID_ANY, "Game of Life!", wxPoint(0,0), wxSize(600,600))
{
	_statusBar = CreateStatusBar();//create status bar

	_statusBar->SetFieldsCount(2);

	wxBoxSizer* _sizer = new wxBoxSizer(wxVERTICAL);

	DrawingPanel* drawingPanel = new DrawingPanel(this, wxSize(), _gameBoard);//omg _gameboard in here was my issue.

	_sizer->Add(drawingPanel, 1, wxEXPAND | wxALL);

	SetSizer(_sizer);

	initializeGrid();

	this->Layout();

	
	
}

void Window::OnSizeChange(wxSizeEvent& _event)
{
	
	this->SetSize(_event.GetSize());

	Refresh();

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

Window::~Window()
{
	
}

