$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
cmake -S . -B build-host -G 'Visual Studio 17 2022' -A x64
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
cmake --build build-host --config Release
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
ctest --test-dir build-host -C Release --output-on-failure
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
py -3 host/campaign.py build-host/Release/ae_campaign.dll
exit $LASTEXITCODE
