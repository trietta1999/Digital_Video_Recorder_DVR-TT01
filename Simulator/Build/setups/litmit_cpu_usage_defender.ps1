Set-ExecutionPolicy RemoteSigned -Scope CurrentUser
Set-MpPreference -ScanAvgCPULoadFactor 20
Set-MpPreference -ScanOnlyIfIdleEnabled $true
Get-MpPreference | Select-Object ScanAvgCPULoadFactor
