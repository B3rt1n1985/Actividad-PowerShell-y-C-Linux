# Script: gestion_usuarios.ps1
# Versión con verbos aprobados de PowerShell

function Get-UsuarioInput {
    $usuario = Read-Host "Introduzca el nombre de usuario"
    return $usuario.Trim()
}

function Test-UsuarioExiste {
    param([string]$usuario)
    
    try {
        $user = Get-LocalUser -Name $usuario -ErrorAction Stop
        return $true, $user
    } catch {
        return $false, $null
    }
}

function Show-Menu {
    Write-Host "`n=== MENÚ DE GESTIÓN DE USUARIOS ===" -ForegroundColor Cyan
    Write-Host "1 - Verificar la existencia de un usuario"
    Write-Host "2 - Conocer el UID de un usuario"
    Write-Host "q - Salir"
    Write-Host "=====================================" -ForegroundColor Cyan
}

function Get-UsuarioUID {
    param([string]$usuario)
    
    $existe, $userInfo = Test-UsuarioExiste -usuario $usuario
    if ($existe) {
        return $userInfo.SID
    } else {
        return $null
    }
}

function Start-UserManagement {
    do {
        Show-Menu
        $opcion = Read-Host "Seleccione una opción"
        
        switch ($opcion) {
            '1' {
                $usuario = Get-UsuarioInput
                $existe, $userInfo = Test-UsuarioExiste -usuario $usuario
                if ($existe) {
                    Write-Host "El usuario '$usuario' EXISTE en el sistema" -ForegroundColor Green
                } else {
                    Write-Host "El usuario '$usuario' NO EXISTE en el sistema" -ForegroundColor Red
                }
            }
            '2' {
                $usuario = Get-UsuarioInput
                $uid = Get-UsuarioUID -usuario $usuario
                if ($uid) {
                    Write-Host "UID del usuario '$usuario': $uid" -ForegroundColor Green
                } else {
                    Write-Host "El usuario '$usuario' NO EXISTE en el sistema" -ForegroundColor Red
                }
            }
            'q' {
                Write-Host "Saliendo del programa..." -ForegroundColor Yellow
                break
            }
            default {
                Write-Host "Opción no válida. Por favor, seleccione 1, 2 o q." -ForegroundColor Red
            }
        }
    } while ($true)
}

# Ejecutar el programa principal
Start-UserManagement