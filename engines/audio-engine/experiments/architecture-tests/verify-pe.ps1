param(
    [Parameter(Mandatory = $true)]
    [string] $File
)
$ErrorActionPreference = "Stop"
$path = (Resolve-Path -LiteralPath $File).Path
$stream = [IO.File]::OpenRead($path)
$reader = [IO.BinaryReader]::new($stream)
try {
    if ($reader.ReadUInt16() -ne 0x5A4D) { throw "Missing MZ header" }
    $stream.Position = 0x3C
    $offset = $reader.ReadUInt32()
    if ($offset -gt ($stream.Length - 6)) { throw "Invalid PE offset" }
    $stream.Position = $offset
    if ($reader.ReadUInt32() -ne 0x00004550) { throw "Missing PE header" }
    $machine = $reader.ReadUInt16()
    $architecture = switch ($machine) {
        0x8664 { "x64" }
        0xAA64 { "ARM64" }
        0x014C { "x86" }
        default { "Unknown" }
    }
} finally {
    $reader.Dispose()
}
[pscustomobject]@{
    File = $path
    Architecture = $architecture
    Machine = ("0x{0:X4}" -f $machine)
    SHA256 = (Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash
}
