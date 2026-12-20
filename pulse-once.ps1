param(
    [Parameter(Mandatory, ParameterSetName='Send')]
    [ValidatePattern('^COM[0-9]+$')]
    [string]$Port,
    [Parameter(Mandatory, ParameterSetName='Preview')]
    [switch]$Preview
)

$ErrorActionPreference = 'Stop'
# One synthetic beat in mV: upstroke, decay, notch, secondary peak, baseline.
$times = @(0, 120, 240, 320, 400, 540, 800)
$levels = @(800, 950, 865, 830, 865, 825, 800)
$samples = for ($ms = 0; $ms -le 800; $ms += 20) {
    $i = 0
    while ($ms -gt $times[$i + 1]) { $i++ }
    $fraction = ($ms - $times[$i]) / ($times[$i + 1] - $times[$i])
    [int][Math]::Round($levels[$i] + $fraction * ($levels[$i + 1] - $levels[$i]))
}

function New-WaveFrame([int]$value) {
    $hi = $value -shr 8
    $lo = $value -band 255
    return ,([byte[]](0xAA,0x55,0x09,$hi,$lo,$hi,$lo,$hi,$lo,0x0D,0x0A))
}

if ($Preview) {
    for ($i = 0; $i -lt $samples.Count; $i++) {
        '{0,3} ms  {1} mV  {2}' -f ($i * 20), $samples[$i], [BitConverter]::ToString((New-WaveFrame $samples[$i]))
    }
    return
}

$serial = [IO.Ports.SerialPort]::new($Port, 115200)
$serial.WriteTimeout = 500
function Send-Frame([byte[]]$bytes) { $serial.Write($bytes, 0, $bytes.Length) }
$serial.Open()
try {
    Send-Frame (New-WaveFrame 800)
    Start-Sleep -Milliseconds 50
    Send-Frame ([byte[]](0xAA,0x55,1,1,0,0,13,10))
    Start-Sleep -Milliseconds 200
    $clock = [Diagnostics.Stopwatch]::StartNew()
    for ($i = 0; $i -lt $samples.Count; $i++) {
        $wait = $i * 20 - $clock.ElapsedMilliseconds
        if ($wait -gt 0) { Start-Sleep -Milliseconds $wait }
        Send-Frame (New-WaveFrame $samples[$i])
    }
    Start-Sleep -Milliseconds 100
}
finally {
    try {
        try {
            Send-Frame (New-WaveFrame 0)
            Start-Sleep -Milliseconds 100
        }
        finally { Send-Frame ([byte[]](0xAA,0x55,5,1,0,0,13,10)) }
    }
    finally { $serial.Dispose() }
}
