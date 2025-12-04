# Script: Evaluacion_Notas.ps1
# Descripcion: Evalua una nota y muestra la categori­a correspondiente

function Evaluar-Nota {
    Write-Host "=== SISTEMA DE EVALUACION DE NOTAS ===" -ForegroundColor Cyan
    
    do {
        $nota = Read-Host "Introduzca la nota (0-100) o 'q' para salir"
        
        if ($nota -eq 'q') {
            Write-Host "Saliendo del programa..." -ForegroundColor Yellow
            break
        }
        
        # Validar que sea un numero
        if (-not ($nota -as [double])) {
            Write-Host "Error: Por favor, introduzca un numero valido" -ForegroundColor Red
            continue
        }
        
        $notaNumerica = [double]$nota
        
        # Validar rango
        if ($notaNumerica -lt 0 -or $notaNumerica -gt 100) {
            Write-Host "Error: La nota debe estar entre 0 y 100" -ForegroundColor Red
            continue
        }
        
        # Evaluar la nota
        Write-Host "Resultado: " -NoNewline
        
        switch ($notaNumerica) {
            { $_ -ge 90 -and $_ -le 100 } { 
                Write-Host "EXELENTE" -ForegroundColor Green
                Write-Host "Rango: Entre 90.00 y 100.00" -ForegroundColor Green
            }
            { $_ -ge 70 -and $_ -le 89.99 } { 
                Write-Host "BUENA" -ForegroundColor Blue
                Write-Host "Rango: Entre 70.00 y 89.99" -ForegroundColor Blue
            }
            { $_ -ge 60 -and $_ -le 69.99 } { 
                Write-Host "SUFICIENTEMENTE" -ForegroundColor Yellow
                Write-Host "Rango: Entre 60.00 y 69.99" -ForegroundColor Yellow
            }
            { $_ -ge 50 -and $_ -le 59.99 } { 
                Write-Host "INSUFICIENTE" -ForegroundColor Magenta
                Write-Host "Rango: Entre 50.00 y 59.99" -ForegroundColor Magenta
            }
            { $_ -lt 49 } { 
                Write-Host "PESIMO" -ForegroundColor Red
                Write-Host "Rango: Inferior a 49" -ForegroundColor Red
            }
        }
        
    } while ($true)
}

# Ejecutar la funciOn principal
Evaluar-Nota