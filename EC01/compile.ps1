$mingwBin = "C:\Users\User\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"
$mingwHome = "C:\Users\User\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64"
$env:Path += ";$mingwBin"
$env:MINGW_HOME = $mingwHome

$action = $args[0]
if (-not $action) { $action = "all" }

switch ($action) {
    "clean" {
        if (Test-Path "build") { Remove-Item -Recurse -Force "build" }
        Write-Output "Cleaned"
    }
    "run" {
        & mingw32-make SHELL=cmd MINGW_HOME=$mingwHome all
        if ($?) {
            Copy-Item "$mingwHome\glfw-3.4.bin.WIN64\lib-mingw-w64\glfw3.dll" "build\" -Force
            & ".\build\main.exe"
        }
    }
    "build" {
        & mingw32-make SHELL=cmd MINGW_HOME=$mingwHome all
        if ($?) {
            Copy-Item "$mingwHome\glfw-3.4.bin.WIN64\lib-mingw-w64\glfw3.dll" "build\" -Force
        }
    }
    default {
        & mingw32-make SHELL=cmd MINGW_HOME=$mingwHome all
        if ($?) {
            Copy-Item "$mingwHome\glfw-3.4.bin.WIN64\lib-mingw-w64\glfw3.dll" "build\" -Force
        }
    }
}
