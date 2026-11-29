; Inno Setup script for WinTimer. Tested with Inno Setup 7.1.1.
; Compile it after build\dist has been prepared (see BUILD.md).

#define MyAppName "WinTimer"
#define MyAppVersion "1.1.0"
#define MyAppPublisher "Ivan Nazarenko"
#define MyAppURL "https://github.com/ivan-nazarenko-ua/WinTimer"
#define MyAppExeName "WinTimer.exe"
#define DoubleAmp(Value) StringChange(Value, "&", "&&")

[Setup]
; NOTE: The value of AppId uniquely identifies this application. Do not use the same AppId value in installers for other applications.
AppId={{280A5F57-0023-4DB2-9D28-828D550F34BB}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}
DefaultDirName={autopf}\{#MyAppName}
UninstallDisplayIcon={app}\{#MyAppExeName}
; Setup runs only on x64 and Windows 11 on Arm, and installs in 64-bit mode there.
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
DisableProgramGroupPage=yes
; Always show the folder page: the portable version may go anywhere (e.g. a USB stick).
DisableDirPage=no
; The portable version is only unpacked: no uninstaller, no entry in "Apps", no shortcuts.
Uninstallable=not IsPortable
; The license page is chosen per language in [Languages].
; Install for the current user by default (no UAC on install or uninstall). "All users" is a choice on the
; "Installation type" page (Setup restarts itself elevated with /ALLUSERS), not Inno's own dialog: that one
; comes before the language dialog and the type page, and asks it for the portable version too.
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=commandline
OutputDir={#SourcePath}build
OutputBaseFilename=wintimer-setup
SetupIconFile={#SourcePath}icons\timer.ico
SolidCompression=yes
WizardStyle=classic dynamic

[Languages]
Name: "ukrainian"; MessagesFile: "compiler:Languages\Ukrainian.isl"; LicenseFile: "{#SourcePath}licenses\INSTALLER-LICENSE.uk.txt"
Name: "english"; MessagesFile: "compiler:Default.isl"; LicenseFile: "{#SourcePath}licenses\INSTALLER-LICENSE.txt"
Name: "french"; MessagesFile: "compiler:Languages\French.isl"; LicenseFile: "{#SourcePath}licenses\INSTALLER-LICENSE.fr.txt"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Check: not IsPortable

[Files]
Source: "{#SourcePath}build\dist\{#MyAppExeName}"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#SourcePath}build\dist\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#SourcePath}licenses\*"; DestDir: "{app}\licenses"; Flags: ignoreversion recursesubdirs createallsubdirs
; NOTE: Don't use "Flags: ignoreversion" on any shared system files.

[Icons]
Name: "{autoprograms}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Check: not IsPortable
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon; Check: not IsPortable

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#DoubleAmp(MyAppName)}}"; Flags: nowait postinstall skipifsilent

[CustomMessages]
english.InstallTypeCaption=Installation type
french.InstallTypeCaption=Type d'installation
ukrainian.InstallTypeCaption=Тип встановлення
english.InstallTypeDescription=Which version of WinTimer do you want?
french.InstallTypeDescription=Quelle version de WinTimer voulez-vous ?
ukrainian.InstallTypeDescription=Яку версію WinTimer встановити?
english.InstallTypeSubCaption=The full version is registered in Windows (Start menu, list of installed apps); it can be installed for you only or, with administrator rights, for all users of this computer (in Program Files). The portable version can be put in any folder, e.g. on a USB stick, and is not registered in Windows (to remove it, just delete its folder). Both work the same way.
french.InstallTypeSubCaption=La version complète est enregistrée dans Windows (menu Démarrer, liste des applications installées) ; elle peut être installée pour vous seul ou, avec des droits d'administrateur, pour tous les utilisateurs de cet ordinateur (dans Program Files). La version portable peut aller dans n'importe quel dossier, par exemple sur une clé USB, et n'est pas enregistrée dans Windows (pour la supprimer, il suffit d'effacer son dossier). Les deux fonctionnent de la même façon.
ukrainian.InstallTypeSubCaption=Повна версія реєструється у Windows (меню «Пуск», список встановлених програм); її можна встановити лише для себе або, з правами адміністратора, для всіх користувачів цього комп'ютера (у Program Files). Портабл-версію можна покласти в будь-яку папку, наприклад на флешку, і вона не реєструється у Windows (щоб її видалити, достатньо видалити її папку). Працюють обидві однаково.
english.InstallTypeFull=Full version for me only (recommended)
french.InstallTypeFull=Version complète pour moi seul (recommandée)
ukrainian.InstallTypeFull=Повна версія лише для мене (рекомендовано)
english.InstallTypeAllUsers=Full version for all users (administrator rights needed)
french.InstallTypeAllUsers=Version complète pour tous les utilisateurs (droits d'administrateur requis)
ukrainian.InstallTypeAllUsers=Повна версія для всіх користувачів (потрібні права адміністратора)
english.ElevationFailed=Could not start the installer with administrator rights:%n%n%1
french.ElevationFailed=Impossible de lancer l'installateur avec des droits d'administrateur :%n%n%1
ukrainian.ElevationFailed=Не вдалося запустити інсталятор з правами адміністратора:%n%n%1
english.InstallTypePortable=Portable version (for a USB stick or any folder)
french.InstallTypePortable=Version portable (pour une clé USB ou n'importe quel dossier)
ukrainian.InstallTypePortable=Портабл-версія (для флешки або будь-якої папки)
english.PortableDirName=WinTimer Portable
french.PortableDirName=WinTimer Portable
ukrainian.PortableDirName=WinTimer Portable
english.PortableInProgramFiles=Without administrator rights the installer cannot write to "%1".%n%nChoose another folder?
french.PortableInProgramFiles=Sans droits d'administrateur, l'installateur ne peut pas écrire dans « %1 ».%n%nChoisir un autre dossier ?
ukrainian.PortableInProgramFiles=Без прав адміністратора інсталятор не зможе записати файли в «%1».%n%nОбрати іншу папку?

[Code]
const
  // Options of the "Installation type" page.
  TypeForMe = 0;
  TypeForAll = 1;
  TypePortable = 2;
  // The key Inno writes for an installed (uninstallable) copy; the GUID must match AppId.
  UninstallKey = 'Software\Microsoft\Windows\CurrentVersion\Uninstall\{280A5F57-0023-4DB2-9D28-828D550F34BB}_is1';
  // The program's settings (settingsmanager.cpp: QSettings "Nova30", "WinTimer").
  OrgSettingsKey = 'Software\Nova30';
  SettingsKey = 'Software\Nova30\WinTimer';
  SE_ERR_ACCESSDENIED = 5; // ShellExecute's answer when the UAC prompt is declined

var
  InstallTypePage: TInputOptionWizardPage;
  WasPortable: Boolean;
  FullDir: String;
  Restarted: Boolean;

// ShellExec refuses to start Setup itself before the installation, so the API is called directly.
function ShellExecute(hwnd: HWND; lpOperation, lpFile, lpParameters, lpDirectory: String;
  nShowCmd: Integer): THandle; external 'ShellExecuteW@shell32.dll stdcall';

// The portable version differs only in where it goes and in not being registered in Windows.
function IsPortable: Boolean;
begin
  Result := (InstallTypePage <> nil) and (InstallTypePage.SelectedValueIndex = TypePortable);
end;

// /PORTABLE (or /PORTABLE=1) on the command line. {param:} alone sees only the "=value" form.
function PortableParam: Boolean;
var
  I: Integer;
begin
  Result := ExpandConstant('{param:portable|0}') <> '0';
  for I := 1 to ParamCount do
    if CompareText(ParamStr(I), '/PORTABLE') = 0 then
      Result := True;
end;

procedure InitializeWizard;
begin
  // After wpWelcome (which is disabled) = the first page, before the license.
  InstallTypePage := CreateInputOptionPage(wpWelcome,
    CustomMessage('InstallTypeCaption'), CustomMessage('InstallTypeDescription'),
    CustomMessage('InstallTypeSubCaption'), True, False);
  InstallTypePage.Add(CustomMessage('InstallTypeFull'));
  InstallTypePage.Add(CustomMessage('InstallTypeAllUsers'));
  InstallTypePage.Add(CustomMessage('InstallTypePortable'));
  // /PORTABLE on the command line picks the portable version (also for /SILENT installs).
  if PortableParam then
    InstallTypePage.SelectedValueIndex := TypePortable
  // /ALLUSERS (also from the restart below): the page is skipped.
  else if IsAdminInstallMode then
    InstallTypePage.SelectedValueIndex := TypeForAll
  // An update of a copy installed only for all users. Not in silent installs: they never ask for elevation.
  else if not WizardSilent and RegKeyExists(HKLM64, UninstallKey) and not RegKeyExists(HKCU, UninstallKey) then
    InstallTypePage.SelectedValueIndex := TypeForAll
  else
    InstallTypePage.SelectedValueIndex := TypeForMe;
end;

// Starts this installer again with administrator rights and /ALLUSERS, in the same language
// (no language dialog) and with the same /DIR=. False if it didn't start (UAC declined, error).
function RestartForAllUsers: Boolean;
var
  Params: String;
  Code: Integer;
begin
  Params := '/ALLUSERS /LANG=' + ActiveLanguage;
  if ExpandConstant('{param:dir|}') <> '' then
    Params := Params + ' /DIR="' + ExpandConstant('{param:dir|}') + '"';
  Code := ShellExecute(WizardForm.Handle, 'runas', ExpandConstant('{srcexe}'), Params, '', SW_SHOWNORMAL);
  Result := Code > 32;
  if not Result and (Code <> SE_ERR_ACCESSDENIED) then
    MsgBox(FmtMessage(CustomMessage('ElevationFailed'), [SysErrorMessage(Code)]), mbError, MB_OK);
end;

// Switching the type swaps the suggested folder; the other one is remembered.
// A folder given by /DIR= is kept.
procedure UpdateSuggestedDir;
begin
  if ExpandConstant('{param:dir|}') <> '' then
    WasPortable := IsPortable
  else if IsPortable and not WasPortable then
  begin
    FullDir := WizardForm.DirEdit.Text;
    WizardForm.DirEdit.Text := ExpandConstant('{userdocs}\') + CustomMessage('PortableDirName');
  end
  else if not IsPortable and WasPortable then
    WizardForm.DirEdit.Text := FullDir;
  WasPortable := IsPortable;
end;

function ShouldSkipPage(PageID: Integer): Boolean;
begin
  // In administrative install mode the choice is already made (/ALLUSERS, maybe with /PORTABLE).
  Result := (PageID = InstallTypePage.ID) and IsAdminInstallMode;
  if Result then
    UpdateSuggestedDir;
end;

procedure CancelButtonClick(CurPageID: Integer; var Cancel, Confirm: Boolean);
begin
  // The elevated copy has taken over: close without "Exit Setup?".
  if Restarted then
    Confirm := False;
end;

function IsInside(const Dir, Parent: String): Boolean;
begin
  Result := (Parent <> '') and
    (Pos(Uppercase(AddBackslash(Parent)), Uppercase(AddBackslash(Dir))) = 1);
end;

function NextButtonClick(CurPageID: Integer): Boolean;
var
  Dir: String;
begin
  Result := True;
  if CurPageID = InstallTypePage.ID then
  begin
    // "For all users" needs administrator rights, which a running process can't get:
    // a new elevated copy of Setup continues from the license page, this one closes.
    // Declined UAC = stay on the page.
    if (InstallTypePage.SelectedValueIndex = TypeForAll) and not IsAdminInstallMode then
    begin
      Result := False;
      if RestartForAllUsers then
      begin
        Restarted := True;
        WizardForm.Close;
      end;
      Exit;
    end;
    // NextButtonClick runs in silent installs too.
    UpdateSuggestedDir;
  end
  else if (CurPageID = wpSelectDir) and IsPortable and not IsAdminInstallMode then
  begin
    // The portable version is installed without administrator rights: Program Files is not writable.
    Dir := WizardForm.DirEdit.Text;
    if IsInside(Dir, ExpandConstant('{commonpf64}')) or IsInside(Dir, ExpandConstant('{commonpf32}')) then
      Result := MsgBox(FmtMessage(CustomMessage('PortableInProgramFiles'), [Dir]),
                       mbConfirmation, MB_YESNO) = IDNO;
  end;
end;

// The program keeps only a few settings (language, "show confirmations", its record of the
// scheduled shutdown) in HKCU\Software\Nova30\WinTimer. They are removed with the program,
// without asking. An already scheduled shutdown itself is not cancelled.
procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
begin
  if CurUninstallStep <> usPostUninstall then
    Exit;
  RegDeleteKeyIncludingSubkeys(HKCU, SettingsKey);
  // Only if nothing else of Nova30 lives there.
  RegDeleteKeyIfEmpty(HKCU, OrgSettingsKey);
end;
