# Verificaci�n exhaustiva de los programas de factorizaci�n LU
# Tests: soluci�n final CORRECTA + PA = LU exacto

$ErrorActionPreference = "Continue"
Set-Location -LiteralPath "C:\Users\mario\OneDrive\Documentos\GitHub\Proyecto-resolucion-de-ecuaciones-por-factorizacion-lu"

$allPass = $true

# Formatting helpers
function Write-Pass($msg) { Write-Host "  [PASS] $msg" -ForegroundColor Green }
function Write-Fail($msg) { Write-Host "  [FAIL] $msg" -ForegroundColor Red; $global:allPass = $false }
function Write-Section($title) { Write-Host "`n========== $title ==========" -ForegroundColor Cyan }

# System 1: 3x3 del ejemplo solicitado
$A1 = @(4.0, -9.0, 2.0, 2.0, -4.0, 6.0, 1.0, -1.0, 3.0)
$b1 = @(5.0, 3.0, 4.0)
$expected1 = @(6.95, 2.5, -0.15)  # x=139/20, y=5/2, z=-3/20

# System 2: 3x3 del ejemplo 1
$A2 = @(2.0, 1.0, 1.0, 4.0, -6.0, 0.0, -2.0, 7.0, 2.0)
$b2 = @(5.0, -2.0, 9.0)
$expected2 = @(1.0, 1.0, 2.0)

# System 3: 3x3 del ejemplo 2
$A3 = @(3.0, 2.0, -4.0, 2.0, 3.0, 3.0, 5.0, -3.0, 1.0)
$b3 = @(3.0, 15.0, 14.0)
$expected3 = @(3.0, 1.0, 2.0)

function Test-Main-Solver($name, $A, $b, $expected, $n) {
    Write-Section "main.exe: $name"
    $inputStr = "$n $($A -join ' ') $($b -join ' ')"
    try {
        $output = $inputStr | & "bin/lu_solver.exe" 2>&1
        $x = @()
        $lines = $output -split "`n"
        foreach ($line in $lines) {
            if ($line -match '^x\d+\s*=\s*([-\d.]+)') {
                $x += [double]$Matches[1]
            }
        }
        if ($x.Count -ne $n) {
            Write-Fail "No se pudieron extraer $n valores de x. Output: $output"
            return
        }
        $ok = $true
        for ($i = 0; $i -lt $n; $i++) {
            if ([Math]::Abs($x[$i] - $expected[$i]) -gt 1e-4) {
                $ok = $false
                Write-Fail "x$($i+1)=$($x[$i]) != $($expected[$i])"
            }
        }
        if ($ok) { Write-Pass "Soluci�n correcta: x=$($x -join ', ')" }
    } catch {
        Write-Fail "Error ejecutando: $_"
    }
}

function Test-Prototipo1-Example($option, $name, $A, $b, $expected, $n) {
    Write-Section "prototipo-1.exe: $name (opcion $option)"
    $inputStr = "$option"
    try {
        $output = $inputStr | & "bin/prototipo-1.exe" 2>&1

        # Verificar que PA - LU = 0 (error m�ximo)
        $matchLU = $output | Select-String 'Error maximo \|P\*A - L\*U\| = ([\d./e+-]+) = ([\d.]+)'
        if ($matchLU.Matches.Count -gt 0) {
            $luErr = [double]$matchLU.Matches[0].Groups[2].Value
            if ($luErr -lt 1e-10) { Write-Pass "PA = LU exacto (error=$luErr)" }
            else { Write-Fail "PA != LU (error=$luErr)" }
        } else {
            Write-Fail "No se encontr� verificaci�n PA=LU"
        }

        # Verificar soluci�n final
        $matchAx = $output | Select-String 'Error maximo \|Ax - b\| = ([\d./e+-]+) = ([\d.]+)'
        if ($matchAx.Matches.Count -gt 0) {
            $axErr = [double]$matchAx.Matches[0].Groups[2].Value
            if ($axErr -lt 1e-10) { Write-Pass "Ax = b exacto (error=$axErr)" }
            else { Write-Fail "Ax != b (error=$axErr)" }
        } else {
            Write-Fail "No se encontr� verificaci�n Ax=b"
        }

        # Extraer soluci�n
        $x = @()
        $lines = $output -split "`n"
        $capture = $false
        foreach ($line in $lines) {
            if ($line -match 'Vector solucion \(fraccion = decimal\):') { $capture = $true; continue }
            if ($capture -and $line -match '^\s+([a-z])\s*=\s*([-\d.]+)') {
                $x += [double]$Matches[2]
            }
        }
        if ($x.Count -eq $n) {
            $ok = $true
            for ($i = 0; $i -lt $n; $i++) {
                if ([Math]::Abs($x[$i] - $expected[$i]) -gt 1e-4) { $ok = $false }
            }
            if ($ok) { Write-Pass "Soluci�n correcta: x=$($x -join ', ')" }
            else { Write-Fail "Soluci�n incorrecta: x=$($x -join ', ') vs esperado=$($expected -join ', ')" }
        }
    } catch {
        Write-Fail "Error ejecutando: $_"
    }

    # Verificar PA=LU matem�ticamente con c�lculo independiente
    Write-Section "Verificaci�n independiente PA=LU para $name"
    try {
        # Reconstruir A
        $AA = New-Object "double[,]" $n, $n
        $idx = 0
        for ($i = 0; $i -lt $n; $i++) {
            for ($j = 0; $j -lt $n; $j++) {
                $AA[$i,$j] = $A[$idx++]
            }
        }
        # Ejecutar descompocicon (sin pivoteo) para obtener L, U
        $inputDec = "$n $($A -join ' ')"
        $decOutput = $inputDec | & "bin/descompocicon.exe" 2>&1
        $L = @()
        $U = @()
        $inL = $false; $inU = $false
        foreach ($line in $decOutput -split "`n") {
            if ($line -match 'Matriz L:') { $inL = $true; $inU = $false; continue }
            if ($line -match 'Matriz U:') { $inL = $false; $inU = $true; continue }
            if ($inL -and $line.Trim() -ne '') {
                $vals = $line.Trim() -split '\s+' | ForEach-Object { [double]$_ }
                $L += ,$vals
            }
            if ($inU -and $line.Trim() -ne '') {
                $vals = $line.Trim() -split '\s+' | ForEach-Object { [double]$_ }
                $U += ,$vals
            }
        }
        if ($L.Count -eq $n -and $U.Count -eq $n) {
            # Calcular L*U
            $LU = New-Object "double[,]" $n, $n
            for ($i = 0; $i -lt $n; $i++) {
                for ($j = 0; $j -lt $n; $j++) {
                    $s = 0.0
                    for ($k = 0; $k -lt $n; $k++) { $s += $L[$i][$k] * $U[$k][$j] }
                    $LU[$i,$j] = $s
                }
            }
            # Calcular error |LU - A|
            $maxErr = 0.0
            for ($i = 0; $i -lt $n; $i++) {
                for ($j = 0; $j -lt $n; $j++) {
                    $err = [Math]::Abs($LU[$i,$j] - $AA[$i,$j])
                    if ($err -gt $maxErr) { $maxErr = $err }
                }
            }
            if ($maxErr -lt 1e-10) { Write-Pass "descompocicon: LU = A exacto (error=$maxErr)" }
            else { Write-Fail "descompocicon: LU != A (error=$maxErr)" }
        } else {
            Write-Fail "No se pudieron extraer L ($($L.Count)) y U ($($U.Count)) de descompocicon"
        }
    } catch {
        Write-Fail "Error en verificaci�n independiente: $_"
    }
}

# === Test 1: main.exe con sistema solicitado ===
Test-Main-Solver "Solicitado (4x-9y+2z=5, ...)" $A1 $b1 $expected1 3

# === Test 2: main.exe con ejemplo 1 ===
Test-Main-Solver "Ejemplo 1 (2x+y+z=5, ...)" $A2 $b2 $expected2 3

# === Test 3: main.exe con ejemplo 2 ===
Test-Main-Solver "Ejemplo 2 (3x+2y-4z=3, ...)" $A3 $b3 $expected3 3

# === Test 4: prototipo-1.exe ejemplo solicitado (opcion 1) ===
Test-Prototipo1-Example 1 "Solicitado" $A1 $b1 $expected1 3

# === Test 5: prototipo-1.exe ejemplo 1 (opcion 2) ===
Test-Prototipo1-Example 2 "Ejemplo 1" $A2 $b2 $expected2 3

# === Test 6: prototipo-1.exe ejemplo 2 (opcion 3) ===
Test-Prototipo1-Example 3 "Ejemplo 2" $A3 $b3 $expected3 3

Write-Section "RESULTADO FINAL"
if ($allPass) { Write-Host "  TODOS LOS TESTS PASARON" -ForegroundColor Green }
else { Write-Host "  ALGUNOS TESTS FALLARON" -ForegroundColor Red }
