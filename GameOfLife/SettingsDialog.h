#pragma once
#include "wx/wx.h"
#include "wx/spinctrl.h"
#include "wx/clrpicker.h"
#include "Settings.h"

class SettingsDialog :
	public wxDialog
{
private:

	int _seed;

	bool _grid;

	bool _grid10;

	bool _isToroidal;

	Settings* _settingsPtr;

	wxSpinCtrl* _gridSizeSpinCtrl;

	wxSpinCtrl* _intervalSpinCtrl;

	wxColourPickerCtrl* _gridColorCtrl;

	wxColourPickerCtrl* _livingCellColorCtrl;

	wxColourPickerCtrl* _deadCellColorCtrl;

	void InitializeControls();

	void OnOkButton(wxCommandEvent& event);

	void OnCancelButton(wxCommandEvent& event);

	DECLARE_EVENT_TABLE();

public:

	SettingsDialog(wxWindow* _parent, Settings* _settings);

	~SettingsDialog();
};
