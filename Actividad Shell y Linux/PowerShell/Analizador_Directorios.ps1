# Script: analizador_directorio.ps1
# Descripción: Analiza tipos de archivos en un directorio

function Get-ContadorArchivos {
    param(
        [string]$rutaDirectorio = "."
    )
    
    # Verificar si el directorio existe
    if (-not (Test-Path $rutaDirectorio -PathType Container)) {
        Write-Host "Error: El directorio '$rutaDirectorio' no existe" -ForegroundColor Red
        return
    }
    
    # Obtener todos los elementos del directorio
    $elementos = Get-ChildItem -Path $rutaDirectorio -Force
    
    # Contadores
    $archivosEstandar = 0
    $subdirectorios = 0
    $archivosEjecutables = 0
    
    # Extensiones consideradas ejecutables
    $extensionesEjecutables = @('.exe', '.bat', '.cmd', '.ps1', '.msi', '.com')
    
    foreach ($elemento in $elementos) {
        if ($elemento.PSIsContainer) {
            $subdirectorios++
        }
        else {
            $archivosEstandar++
            
            # Verificar si es ejecutable
            $extension = [System.IO.Path]::GetExtension($elemento.Name).ToLower()
            if ($extensionesEjecutables -contains $extension) {
                $archivosEjecutables++
            }
        }
    }
    
    # Mostrar resultados
    Write-Host "`n=== ANÁLISIS DEL DIRECTORIO ===" -ForegroundColor Cyan
    Write-Host "Directorio analizado: $(Resolve-Path $rutaDirectorio)" -ForegroundColor White
    Write-Host "--------------------------------" -ForegroundColor Gray
    Write-Host "Archivos estándar: $archivosEstandar" -ForegroundColor Green
    Write-Host "Subdirectorios: $subdirectorios" -ForegroundColor Blue
    Write-Host "Archivos ejecutables: $archivosEjecutables" -ForegroundColor Yellow
    Write-Host "TOTAL elementos: $($elementos.Count)" -ForegroundColor Magenta
    
    # Mostrar lista de ejecutables
    if ($archivosEjecutables -gt 0) {
        Write-Host "`nArchivos ejecutables encontrados:" -ForegroundColor Cyan
        $ejecutables = $elementos | Where-Object {
            -not $_.PSIsContainer -and 
            $extensionesEjecutables -contains [System.IO.Path]::GetExtension($_.Name).ToLower()
        }
        $ejecutables | Format-Table Name, Length, LastWriteTime -AutoSize
    }
}

# Uso del script
if ($args.Count -gt 0) {
    Get-ContadorArchivos -rutaDirectorio $args[0]
}
else {
    $ruta = Read-Host "Introduzca la ruta del directorio (Enter para directorio actual)"
    if ($ruta -eq "") {
        Get-ContadorArchivos
    }
    else {
        Get-ContadorArchivos -rutaDirectorio $ruta
    }
}