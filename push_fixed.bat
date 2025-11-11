@echo off
echo ========================================
echo   Push to GitHub - PortProxy Manager
echo ========================================
echo.
echo Make sure you created the repository on GitHub first!
echo Repository name: PortProxy-Manager
echo.
pause

echo Adding all files...
git add .

echo.
echo Creating commit...
git commit -m "Initial commit: Port Proxy Manager with IP history feature"

echo.
echo Adding remote...
git remote add origin https://github.com/pranav158/PortProxy-Manager.git

echo.
echo Pushing to GitHub...
git push -u origin main

echo.
echo ========================================
echo   Done! Check: https://github.com/pranav158/PortProxy-Manager
echo ========================================
pause
