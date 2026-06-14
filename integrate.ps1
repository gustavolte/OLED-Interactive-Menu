# Script para integrar as novas funcionalidades

Write-Host "=== Integração de Novas Funcionalidades ===" -ForegroundColor Cyan
Write-Host ""

# Ler arquivo original
$displayOled = Get-Content "display_oled.c" -Raw

# Ler novas funcionalidades (pulando as primeiras 2 linhas de comentário)
$newFeaturesLines = Get-Content "new_features.c"
$newFeatures = ($newFeaturesLines | Select-Object -Skip 2) -join "`r`n"

# Encontrar posição do main
$mainPos = $displayOled.IndexOf("int main()")

if ($mainPos -eq -1) {
    Write-Host "ERRO: Função main() não encontrada!" -ForegroundColor Red
    exit 1
}

# Inserir novo código antes do main
$beforeMain = $displayOled.Substring(0, $mainPos)
$fromMain = $displayOled.Substring($mainPos)

$newContent = $beforeMain + $newFeatures + "`r`n`r`n" + $fromMain

# Salvar backup
Copy-Item "display_oled.c" "display_oled.c.backup" -Force
Write-Host "✓ Backup criado: display_oled.c.backup" -ForegroundColor Green

# Salvar novo arquivo
$newContent | Set-Content "display_oled.c" -NoNewline

Write-Host "✓ Código integrado com sucesso!" -ForegroundColor Green
Write-Host ""
Write-Host "Próximo passo: Compilar o projeto" -ForegroundColor Yellow
Write-Host "Execute: cd build && cmake .. && make" -ForegroundColor White
