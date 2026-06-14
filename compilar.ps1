# 🔧 Compilação Manual - Script PowerShell

Write-Host "=== Compilando Projeto OLED ===" -ForegroundColor Cyan
Write-Host ""

# Verificar se Pico SDK está instalado
if (!(Test-Path "C:\Users\seu_b\.pico-sdk\sdk\1.5.1")) {
    Write-Host "ERRO: Pico SDK não encontrado!" -ForegroundColor Red
    Write-Host "Baixe e instale: https://github.com/raspberrypi/pico-setup-windows/releases/latest" -ForegroundColor Yellow
    exit 1
}

Write-Host "✓ Pico SDK encontrado" -ForegroundColor Green

# Definir variáveis de ambiente
$env:PICO_SDK_PATH = "C:\Users\seu_b\.pico-sdk\sdk\1.5.1"
$env:PICO_BOARD = "pico_w"

Write-Host "✓ Variáveis configuradas" -ForegroundColor Green
Write-Host ""

# Navegar para pasta build
Set-Location -Path ".\build"

Write-Host "Limpando build anterior..." -ForegroundColor Yellow
Remove-Item * -Recurse -Force -ErrorAction SilentlyContinue

Write-Host ""
Write-Host "IMPORTANTE:" -ForegroundColor Yellow
Write-Host "Para compilar, você precisa do instalador completo do Pico SDK." -ForegroundColor White
Write-Host ""
Write-Host "Passos:" -ForegroundColor Cyan
Write-Host "1. Baixe: https://github.com/raspberrypi/pico-setup-windows/releases/latest" -ForegroundColor White
Write-Host "2. Execute o arquivo .exe" -ForegroundColor White  
Write-Host "3. Após instalar, use 'Pico Developer Command Prompt' do menu Iniciar" -ForegroundColor White
Write-Host "4. Execute:" -ForegroundColor White
Write-Host "   cd `"$PWD`"" -ForegroundColor Gray
Write-Host "   cmake -G `"NMake Makefiles`" .." -ForegroundColor Gray
Write-Host "   nmake" -ForegroundColor Gray
Write-Host ""
Write-Host "OU use o VS Code com CMake Tools após instalar o SDK completo!" -ForegroundColor Cyan
