@echo off
echo ========================================
echo   Push to GitHub - PortProxy Manager
echo ========================================
echo.

REM Check if git is installed
git --version >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: Git is not installed or not in PATH
    echo Please install Git from https://git-scm.com/
    pause
    exit /b 1
)

echo Step 1: Initializing Git repository...
git init

echo.
echo Step 2: Adding files...
git add .

echo.
echo Step 3: Creating initial commit...
git commit -m "Initial commit: Port Proxy Manager with IP history feature"

echo.
echo Step 4: Setting main branch...
git branch -M main

echo.
echo ========================================
echo   IMPORTANT: Enter your GitHub username
echo ========================================
set /p GITHUB_USER="GitHub Username: "

echo.
echo Step 5: Adding remote repository...
git remote add origin https://github.com/%GITHUB_USER%/PortProxy-Manager.git

echo.
echo Step 6: Pushing to GitHub...
git push -u origin main

echo.
echo ========================================
echo   SUCCESS! Repository pushed to GitHub
echo ========================================
echo.
echo Repository URL: https://github.com/%GITHUB_USER%/PortProxy-Manager
echo.
pause
