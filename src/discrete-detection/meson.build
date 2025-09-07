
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

if libdrm.found() and drm_xe
  xe_deps = [gio, gudev, libdrm]
  xe_discrete = executable('switcheroo-control-check-discrete-xe',
    files('xe.c'),
    dependencies: xe_deps,
    include_directories: libdrm.get_pkgconfig_variable('includedir'),
    install: true,
    install_dir: libexecdir,
  )
endif

if vulkan.found()
  vulkan_deps = [gio, gudev, vulkan]
  vulkan_discrete = executable('switcheroo-control-check-discrete-vulkan',
    files('vulkan.c'),
    dependencies: vulkan_deps,
    include_directories: libdrm.get_pkgconfig_variable('includedir'),
    install: true,
    install_dir: libexecdir,
  )
endif
