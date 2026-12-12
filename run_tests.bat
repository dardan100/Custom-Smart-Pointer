@echo off

echo ============================
echo Running UniquePtr Tests
echo ============================

g++ -std=c++17 -Wall -Wextra -Wpedantic tests/UniquePtrTests.cpp -o UniquePtrTests.exe

if errorlevel 1 goto failed

UniquePtrTests.exe

if errorlevel 1 goto failed

echo ============================
echo Running SharedPtr Tests
echo ============================

g++ -std=c++17 -Wall -Wextra -Wpedantic tests/SharedPtrTests.cpp -o SharedPtrTests.exe

if errorlevel 1 goto failed

SharedPtrTests.exe

if errorlevel 1 goto failed

echo ============================
echo Running WeakPtr Tests
echo ============================

g++ -std=c++17 -Wall -Wextra -Wpedantic tests/WeakPtrTests.cpp -o WeakPtrTests.exe

if errorlevel 1 goto failed

WeakPtrTests.exe

if errorlevel 1 goto failed

echo.
echo ============================
echo ALL TESTS PASSED!
echo ============================

exit /b 0

:failed

echo.
echo ============================
echo TESTS FAILED!
echo ============================

exit /b 1
