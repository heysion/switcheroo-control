if libdrm_amdgpu.found()
  amdgpu_mock_lib = shared_library(
    'drm_amdgpu_mock',
    files('libdrm_amdgpu_mock.c'),
    dependencies: libdrm_amdgpu
  )

  test(
    'test amdgpu detection with invalid device',
    amdgpu_discrete,
    args: ['NO_GPU'],
    env: environment({'LD_PRELOAD': amdgpu_mock_lib.full_path()}),
    should_fail: true
  )

  test(
    'test amdgpu detection with non-AMD GPU',
    amdgpu_discrete,
    args: ['OTHER_GPU'],
    env: environment({'LD_PRELOAD': amdgpu_mock_lib.full_path()}),
    should_fail: true
  )

  test(
    'test amdgpu detection with AMD APU',
    amdgpu_discrete,
    args: ['AMDGPU_IGPU'],
    env: environment({'LD_PRELOAD': amdgpu_mock_lib.full_path()}),
    should_fail: true
  )

  test(
    'test amdgpu detection with AMD GPU',
    amdgpu_discrete,
    args: ['AMDGPU_DGPU'],
    env: environment({'LD_PRELOAD': amdgpu_mock_lib.full_path()}),
    should_fail: false
  )
endif
