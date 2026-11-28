test_include = include_directories('../src/backend')

foreach name : ['conversation-query', 'account-manager']
  test_exe = executable('test-' + name, 'test-' + name + '.c',
    dependencies: [stamp_backend_dep, config_h],
    include_directories: test_include,
  )
  test(name, test_exe)
endforeach
