#include "SettingsDialog.h"

BEGIN_EVENT_TABLE(SettingsDialog, wxDialog)
EVT_BUTTON(wxID_OK, SettingsDialog::OnOkButton)
EVT_BUTTON(wxID_CANCEL, SettingsDialog::OnCancelButton)
END_EVENT_TABLE()

SettingsDialog::SettingsDialog(wxWindow* _parent, Settings* _settings)
	: wxDialog(_parent, wxID_ANY, "Settings: ", wxDefaultPosition, wxDefaultSize)
{
	_settingsPtr = _settings;
	InitializeControls();
}

void SettingsDialog::InitializeControls()
{
	wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

	wxBoxSizer* _gridSizeSizer = new wxBoxSizer(wxHORIZONTAL);// Grid size control (wxSpinCtrl)
	_gridSizeSizer->Add(new wxStaticText(this, wxID_ANY, "Grid Size:                                 "), 0, wxALIGN_CENTER_VERTICAL);
	_gridSizeSpinCtrl = new wxSpinCtrl(this, wxID_ANY, wxString::Format("%d", _settingsPtr->_gridSize));
	_gridSizeSizer->Add(_gridSizeSpinCtrl, 0, wxALIGN_CENTER_VERTICAL);
	mainSizer->Add(_gridSizeSizer, 0, wxALIGN_RIGHT | wxALL, 10);

	wxBoxSizer* _intervalSizer = new wxBoxSizer(wxHORIZONTAL);// Interval size control (wxSpinCtrl)
	_intervalSizer->Add(new wxStaticText(this, wxID_ANY, "Interval:                                   "), 0, wxALIGN_CENTER_VERTICAL);
	_intervalSpinCtrl = new wxSpinCtrl(this, wxID_ANY, wxString::Format("%d", _settingsPtr->_timerInt));
	_intervalSizer->Add(_intervalSpinCtrl, 0, wxALIGN_CENTER_VERTICAL);
	mainSizer->Add(_intervalSizer, 0, wxALIGN_RIGHT | wxALL, 10);

	wxBoxSizer* _livingCellColorSizer = new wxBoxSizer(wxHORIZONTAL);// Color picker control (wxColourPickerCtrl)
	_livingCellColorSizer->Add(new wxStaticText(this, wxID_ANY, "Living Cell Color: "), 0, wxALIGN_CENTER_VERTICAL);
	_livingCellColorCtrl = new wxColourPickerCtrl(this, wxID_ANY, _settingsPtr->GetLivingColor());
	_livingCellColorSizer->Add(_livingCellColorCtrl, 0, wxALIGN_CENTER_VERTICAL);
	mainSizer->Add(_livingCellColorSizer, 0, wxALIGN_RIGHT | wxALL, 10);

	wxBoxSizer* _deadCellColorSizer = new wxBoxSizer(wxHORIZONTAL);
	_deadCellColorSizer->Add(new wxStaticText(this, wxID_ANY, "Dead Cell Color:   "), 0, wxALIGN_CENTER_VERTICAL);
	_deadCellColorCtrl = new wxColourPickerCtrl(this, wxID_ANY, _settingsPtr->GetDeadColor());
	_deadCellColorSizer->Add(_deadCellColorCtrl, 0, wxALIGN_CENTER_VERTICAL);
	mainSizer->Add(_deadCellColorSizer, 0, wxALIGN_RIGHT | wxALL, 10);

	wxBoxSizer* _gridColorSizer = new wxBoxSizer(wxHORIZONTAL);// Grid size control (wxSpinCtrl)
	_gridColorSizer->Add(new wxStaticText(this, wxID_ANY, "Grid Color:            "), 0, wxALIGN_CENTER_VERTICAL);
	_gridColorCtrl = new wxColourPickerCtrl(this, wxID_ANY, _settingsPtr->GetGridColor());
	_gridColorSizer->Add(_gridColorCtrl, 0, wxALIGN_CENTER_VERTICAL);
	mainSizer->Add(_gridColorSizer, 0, wxALIGN_RIGHT | wxALL, 10);

	// OK and Cancel buttons
	wxSizer* buttonSizer = CreateButtonSizer(wxOK | wxCANCEL);
	mainSizer->Add(buttonSizer, 0, wxALIGN_RIGHT | wxALL, 10);

	SetSizerAndFit(mainSizer);
}

void SettingsDialog::OnOkButton(wxCommandEvent& event)
{
	// Save settings from controls to settingsPtr
	_settingsPtr->_gridSize = _gridSizeSpinCtrl->GetValue();

	_settingsPtr->_timerInt = _intervalSpinCtrl->GetValue();

	_settingsPtr->SetLivingColor(_livingCellColorCtrl->GetColour());

	_settingsPtr->SetDeadColor(_deadCellColorCtrl->GetColour());

	_settingsPtr->SetGridColor(_gridColorCtrl->GetColour());

	//_settingsPtr->_showgrid = _grid;

	//_settingsPtr->_showgrid10 = _grid10;

	_settingsPtr->mseed = _seed;

	_settingsPtr->_isinfinite = _isToroidal;

	_settingsPtr->SaveSettings("settings.bin");

	Refresh();

	EndModal(wxID_OK);

	event.Skip();
}

void SettingsDialog::OnCancelButton(wxCommandEvent& event)
{
	EndModal(wxID_CANCEL);

	event.Skip();
}

SettingsDialog::~SettingsDialog()
{
}