
if libdrm_amdgpu.found()
  amdgpu_deps = [gio, gudev, libdrm_amdgpu]
  amdgpu_discrete = executable('switcheroo-control-check-discrete-amdgpu',
    files('amdgpu.c'),
    dependencies: amdgpu_deps,
    install: true,
    install_dir: libexecdir,
  )
endif
