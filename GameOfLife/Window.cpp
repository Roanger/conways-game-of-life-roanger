#include "Window.h"
#include "DrawingPanel.h"

wxBEGIN_EVENT_TABLE(Window, wxFrame)
	EVT_SIZE(Window::OnSizeChange)
wxEND_EVENT_TABLE()

//set window size back to 200 x 200 for 1.8
Window::Window() : wxFrame(nullptr, wxID_ANY, "Game of Life!", wxPoint(0,0), wxSize(400,600))
{
	this->Bind(wxEVT_SIZE, &Window::OnSizeChange, this);

	wxBoxSizer* _sizer = new wxBoxSizer(wxVERTICAL);

	DrawingPanel* drawingPanel = new DrawingPanel(this, wxSize());

	_sizer->Add(drawingPanel, 1, wxEXPAND | wxALL);

	SetSizer(_sizer);

	Layout();

	
	
}

void Window::OnSizeChange(wxSizeEvent& _event)
{
	
	this->SetSize(_event.GetSize());

	Refresh();

	_event.Skip();

}

Window::~Window()
{
	
}

