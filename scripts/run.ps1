.\scripts\example.ps1

#這是因為 Windows PowerShell 與 Bash 的路徑分隔符號不同。
#你使用的是 Windows 路徑 \，但 Bash 將反斜線 \ 視為跳脫字元（Escape Character）。
bash ./scripts/example.sh


.\scripts\example.bat

echo $LASTEXITCODE