[System.Console]::OutputEncoding = [System.Text.Encoding]::UTF8
$ErrorActionPreference = "Stop"

$tests = @(
    @{ n=3; A=@(4,-1,0,-1,4,-1,0,-1,4); x=@(1.0,2.0,3.0); b=@(2.0,4.0,10.0) }
    @{ n=4; A=@(5,1,0,0,1,5,1,0,0,1,5,1,0,0,1,5); x=@(1.0,2.0,3.0,4.0); b=@(7.0,14.0,21.0,23.0) }
    @{ n=5; A=@(6,1,0,0,0,1,6,1,0,0,0,1,6,1,0,0,0,1,6,1,0,0,0,1,6); x=@(1.0,2.0,3.0,4.0,5.0); b=@(8.0,16.0,24.0,32.0,34.0) }
    @{ n=6; A=@(7,1,0,0,0,0,1,7,1,0,0,0,0,1,7,1,0,0,0,0,1,7,1,0,0,0,0,1,7,1,0,0,0,0,1,7); x=@(1.0,2.0,3.0,4.0,5.0,6.0); b=@(9.0,18.0,27.0,36.0,45.0,47.0) }
)

function Run-Solver($n, $A_values, $b_values) {
    $inputStr = "$n" + ($A_values | ForEach-Object { " $_" }) + ($b_values | ForEach-Object { " $_" })
    $lines = @($inputStr | & ".\bin\lu_solver.exe" 2>&1)
    $x = @{}
    foreach ($line in $lines) {
        for ($i = 1; $i -le $n; $i++) {
            $pat = "x$i = "
            $idx = $line.IndexOf($pat)
            if ($idx -ge 0) {
                $rest = $line.Substring($idx + $pat.Length).Trim()
                $end = $rest.IndexOf(' ')
                if ($end -lt 0) { $end = $rest.Length }
                $x[$i] = [double]$rest.Substring(0, $end)
            }
        }
    }
    return $x
}

function H($text) { return [System.Web.HttpUtility]::HtmlEncode($text) }

# === Construir HTML ===
$SW = New-Object System.IO.StringWriter
$SW.WriteLine('<!DOCTYPE html>')
$SW.WriteLine('<html lang="es"><head>')
$SW.WriteLine('<meta charset="UTF-8">')
$SW.WriteLine('<meta name="viewport" content="width=device-width,initial-scale=1.0">')
$SW.WriteLine('<title>Verificacion LU - Resultados</title>')
$SW.WriteLine('<style>
body{font-family:Segoe UI,Arial,sans-serif;background:#f0f2f5;color:#1a1a2e;padding:20px}
h1{text-align:center;color:#16213e;font-size:26px;margin-bottom:4px}
.sub{text-align:center;color:#888;font-size:13px;margin-bottom:25px}
.card{background:#fff;border-radius:10px;box-shadow:0 2px 15px rgba(0,0,0,.07);margin-bottom:22px;overflow:hidden}
.ch{color:#fff;padding:14px 22px;font-size:16px;font-weight:600;display:flex;justify-content:space-between;align-items:center}
.cp{background:linear-gradient(135deg,#11998e,#38ef7d)}
.cf{background:linear-gradient(135deg,#eb3349,#f45c43)}
.badge{background:rgba(255,255,255,.2);padding:3px 12px;border-radius:20px;font-size:12px}
.cb{padding:18px 22px}
.st{font-weight:600;color:#555;font-size:12px;text-transform:uppercase;margin:10px 0 6px;letter-spacing:.5px}
.matrix{font-family:Cascadia Code,Consolas,monospace;font-size:13px;background:#f8f9fa;padding:10px 14px;border-radius:6px;display:inline-block;line-height:1.7;border:1px solid #e9ecef}
.matrix .r{white-space:nowrap}
.matrix .r:before{content:"| ";color:#999}
.matrix .r:after{content:" |";color:#999}
.matrix .n{display:inline-block;min-width:40px;text-align:right;padding:0 3px}
.vec{font-family:Cascadia Code,Consolas,monospace;font-size:13px;background:#f8f9fa;padding:6px 14px;border-radius:6px;display:inline-block;border:1px solid #e9ecef}
table.t{width:100%;border-collapse:collapse;margin-top:8px;font-size:13px}
table.t th{background:#f8f9fa;padding:8px 10px;text-align:left;font-weight:600;color:#555;border-bottom:2px solid #dee2e6}
table.t td{padding:8px 10px;border-bottom:1px solid #f0f0f0}
tr:hover td{background:#f8f9ff}
.ok{color:#11998e;font-weight:700}
.fail{color:#eb3349;font-weight:700}
.errf{font-family:Consolas,monospace;text-align:right}
.sum{display:grid;grid-template-columns:repeat(4,1fr);gap:12px;margin:20px 0}
.sc{background:#fff;border-radius:8px;padding:14px;text-align:center;box-shadow:0 2px 8px rgba(0,0,0,.05)}
.sc .l{font-size:11px;color:#999;text-transform:uppercase}
.sc .v{font-size:24px;font-weight:700;margin:4px 0}
.vp{color:#11998e}
.vf{color:#eb3349}
.foot{text-align:center;color:#bbb;font-size:11px;margin-top:25px;padding:10px}
.flex{display:flex;gap:25px;flex-wrap:wrap;align-items:flex-start}
</style></head><body>')

$SW.WriteLine("<h1>Verificacion del Solver LU</h1>")
$date = Get-Date -Format "dd/MM/yyyy HH:mm"
$SW.WriteLine("<p class='sub'>Pruebas automaticas con matrices diagonales dominantes &mdash; $date</p>")

$total = $tests.Count
$passed = 0

foreach ($test in $tests) {
    $n = $test.n
    $A = $test.A
    $b = $test.b
    $x_exp = $test.x
    $x_comp = Run-Solver $n $A $b

    $maxErr = 0.0
    $errs = @()
    for ($i = 1; $i -le $n; $i++) {
        $e = [Math]::Abs($x_comp[$i] - $x_exp[$i-1])
        $errs += $e
        if ($e -gt $maxErr) { $maxErr = $e }
    }
    $isPass = $maxErr -lt 1e-10
    if ($isPass) { $passed++ }

    $cls = if ($isPass) { "cp" } else { "cf" }
    $label = if ($isPass) { "PASA" } else { "FALLA" }
    $errStr = "{0:E2}" -f $maxErr
    $name = "Sistema ${n}x${n}"

    $SW.WriteLine("<div class='card'><div class='ch $cls'>")
    $SW.WriteLine("<span>$name</span>")
    $SW.WriteLine("<span class='badge'>Error max: $errStr &mdash; $label</span>")
    $SW.WriteLine("</div><div class='cb'>")

    # Matriz A
    $SW.WriteLine("<div class='flex'>")
    $SW.WriteLine("<div><div class='st'>Matriz A</div><div class='matrix'>")
    for ($i = 0; $i -lt $n; $i++) {
        $SW.Write("<div class='r'>")
        for ($j = 0; $j -lt $n; $j++) {
            $v = $A[$i*$n + $j]
            $SW.Write("<span class='n'>$v</span>")
        }
        $SW.WriteLine("</div>")
    }
    $SW.WriteLine("</div></div>")

    # Vector b
    $bStr = ($b | ForEach-Object { "{0:F1}" -f $_ }) -join ", "
    $SW.WriteLine("<div><div class='st'>Vector b</div>")
    $SW.WriteLine("<div class='vec'>[ $bStr ]</div></div>")
    $SW.WriteLine("</div>")

    # Tabla de resultados
    $SW.WriteLine("<div class='st' style='margin-top:15px'>Solucion</div>")
    $SW.WriteLine("<table class='t'><thead><tr><th>Variable</th><th>Obtenido</th><th>Esperado</th><th>Error</th><th></th></tr></thead><tbody>")
    for ($i = 1; $i -le $n; $i++) {
        $cs = "{0:F10}" -f $x_comp[$i]
        $es = "{0:F1}" -f $x_exp[$i-1]
        $es2 = "{0:E2}" -f $errs[$i-1]
        $vcls = if ($errs[$i-1] -lt 1e-10) { "ok" } else { "fail" }
        $icon = if ($errs[$i-1] -lt 1e-10) { "&#10003;" } else { "&#10007;" }
        $SW.WriteLine("<tr><td>x$i</td><td>$cs</td><td>$es</td><td class='errf'>$es2</td><td class='$vcls'>$icon</td></tr>")
    }
    $SW.WriteLine("</tbody></table></div></div>")
}

# Summary
$failed = $total - $passed
$finalText = if ($failed -eq 0) { "TODAS LAS PRUEBAS PASARON" } else { "ALGUNAS PRUEBAS FALLARON" }
$finalCls = if ($failed -eq 0) { "vp" } else { "vf" }

$SW.WriteLine("<div class='sum'>")
$SW.WriteLine("<div class='sc'><div class='l'>Total pruebas</div><div class='v'>$total</div></div>")
$SW.WriteLine("<div class='sc'><div class='l'>Pasaron</div><div class='v vp'>$passed</div></div>")
$SW.WriteLine("<div class='sc'><div class='l'>Fallaron</div><div class='v vf'>$failed</div></div>")
$SW.WriteLine("<div class='sc'><div class='l'>Estado</div><div class='v $finalCls' style='font-size:16px'>$finalText</div></div>")
$SW.WriteLine("</div>")

$SW.WriteLine("<div class='foot'>Generado por test_verificacion.ps1 &bull; $date</div>")
$SW.WriteLine("</div></body></html>")

# Guardar
$htmlPath = "test_resultados.html"
$SW.ToString() | Out-File -FilePath $htmlPath -Encoding utf8 -Force

Write-Host "Reporte generado: $htmlPath"
Start-Process (Resolve-Path $htmlPath).Path
