
if libdrm_amdgpu.found()
  amdgpu_deps = [gio, gudev, libdrm_amdgpu]
  amdgpu_discrete = executable('switcheroo-control-check-discrete-amdgpu',
    files('amdgpu.c'),
    dependencies: amdgpu_deps,
    install: true,
    install_dir: libexecdir,
  )
endif

if libdrm.found() and libdrm_nouveau.found()
  nouveau_deps = [gio, gudev, libdrm, libdrm_nouveau]
  nouveau_discrete = executable('switcheroo-control-check-discrete-nouveau',
    files('nouveau.c'),
    dependencies: nouveau_deps,
    install: true,
    install_dir: libexecdir,
  )
endif
