
$current_dir = $PSScriptRoot
$source_dir  = Join-Path $current_dir "Source"
$spirv_dir   = Join-Path $current_dir "spirv"

if (!(Test-Path $spirv_dir)) {
    New-Item -ItemType Directory -Path $spirv_dir | Out-Null
}

$shader_list = @(
    @{ stage = "comp"; file_name = "Gradient.comp.glsl" },
    @{ stage = "comp"; file_name = "GradientColor.comp.glsl" },
    @{ stage = "comp"; file_name = "Sky.comp.glsl" }
)

foreach ($source in $shader_list)
{
    $source_name = Join-Path $source_dir $source.file_name
    $out_name    = Join-Path $spirv_dir ($source.file_name + ".spv")

    Write-Host "Compiling $($source.file_name) [$($source.stage)] -> $out_name"
    glslangValidator.exe -V -S $source.stage --target-env vulkan1.3 -g $source_name -o $out_name

    if ($LASTEXITCODE -ne 0) {
        Write-Error "Failed to compile $($source.file_name)"
        exit 1
    }
}
