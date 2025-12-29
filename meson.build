project('xdebug', 'c',
  version : '1.0.0',
  default_options : [
    'warning_level=3',
    'c_std=c99',
    'optimization=2',
    'debug=true'
  ]
)

# Add include directories
inc_dir = include_directories('include')

# Source files
src_files = [
  'src/main.c',
  'src/assembler.c',
  'src/commands.c',
  'src/debugger.c',
  'src/disasm.c',
  'src/fileio.c',
  'src/host_detect.c',
  'src/utils.c',
  'src/arch/arch_common.c',
  'src/arch/arm64_disasm.c',
  'src/arch/arm_disasm.c',
  'src/arch/x86_64_disasm.c',
  'src/arch/x86_disasm.c',
  'src/arch/x86_long_disasm.c',
  'src/arch/x86_prot_disasm.c',
  'src/arch/x86_real_disasm.c'
]

# Main executable
xdebug_exe = executable('xdebug',
  src_files,
  include_directories : inc_dir,
  install : true,
  install_dir : get_option('bindir')
)

# Unit tests
unit_test_sources = [
  'tests/unit_tests.c'
]

# Get all source files except main.c for unit tests
unit_test_deps = []
foreach src : src_files
  if not src.contains('main.c')
    unit_test_deps += src
  endif
endforeach

unit_tests = executable('unit_tests',
  unit_test_sources + unit_test_deps,
  include_directories : inc_dir,
  build_by_default : false
)

# Register unit tests
test('unit_tests', unit_tests)

# Integration test scripts
test_scripts_dir = meson.current_source_dir() / 'tests' / 'scripts'

# Basic functionality test
test('basic_functionality',
  find_program('bash'),
  args : ['-c', '''
    cd @0@
    echo "B8 01 00 00 00 CD 80" | xxd -r -p > test_input.bin
    @1@ --arch x86_64 --disasm test_input.bin
    rm -f test_input.bin
  '''.format(meson.current_build_dir(), xdebug_exe.full_path())],
  depends : xdebug_exe,
  timeout : 30
)

# Quick smoke test
test('quick_smoke',
  find_program('bash'),
  args : ['-c', '''
    cd @0@
    echo -e '\xb8\x01\x00\x00\x00\xcd\x80' > test.bin
    @1@ --arch x86 --disasm test.bin
    rm -f test.bin
  '''.format(meson.current_build_dir(), xdebug_exe.full_path())],
  depends : xdebug_exe,
  timeout : 30
)

# Disassembly tests (if script exists)
disasm_test_script = test_scripts_dir / 'test_disasm.sh'
if run_command('test', '-f', disasm_test_script, check : false).returncode() == 0
  test('disasm_tests',
    find_program('bash'),
    args : [disasm_test_script],
    env : {'XDEBUG_BIN' : xdebug_exe.full_path()},
    workdir : meson.current_source_dir(),
    depends : xdebug_exe,
    timeout : 60
  )
endif

# File I/O tests (if script exists)
fileio_test_script = test_scripts_dir / 'test_fileio.sh'
if run_command('test', '-f', fileio_test_script, check : false).returncode() == 0
  test('fileio_tests',
    find_program('bash'),
    args : [fileio_test_script],
    env : {'XDEBUG_BIN' : xdebug_exe.full_path()},
    workdir : meson.current_source_dir(),
    depends : xdebug_exe,
    timeout : 60
  )
endif

# Commands tests (if script exists)
commands_test_script = test_scripts_dir / 'test_commands.sh'
if run_command('test', '-f', commands_test_script, check : false).returncode() == 0
  test('commands_tests',
    find_program('bash'),
    args : [commands_test_script],
    env : {'XDEBUG_BIN' : xdebug_exe.full_path()},
    workdir : meson.current_source_dir(),
    depends : xdebug_exe,
    timeout : 60
  )
endif

# All integration tests (if script exists)
all_tests_script = test_scripts_dir / 'run_all_tests.sh'
if run_command('test', '-f', all_tests_script, check : false).returncode() == 0
  test('integration_tests',
    find_program('bash'),
    args : [all_tests_script],
    env : {'XDEBUG_BIN' : xdebug_exe.full_path()},
    workdir : meson.current_source_dir() / 'tests' / 'scripts',
    depends : xdebug_exe,
    timeout : 120
  )
endif

# Architecture-specific tests
arch_test_dir = meson.current_source_dir() / 'tests' / 'arch'
arch_makefile = arch_test_dir / 'Makefile'
if run_command('test', '-f', arch_makefile, check : false).returncode() == 0
  test('arch_tests',
    find_program('make'),
    args : ['test-all'],
    env : {'XDEBUG_BIN' : xdebug_exe.full_path()},
    workdir : arch_test_dir,
    depends : xdebug_exe,
    timeout : 120
  )
endif

# Custom targets for different build types
run_target('debug',
  command : [
    find_program('meson'),
    'configure',
    '-Doptimization=0',
    '-Ddebug=true',
    '-Dc_args=-DDEBUG -g3'
  ]
)

run_target('release',
  command : [
    find_program('meson'),
    'configure',
    '-Doptimization=3',
    '-Ddebug=false',
    '-Dc_args=-DNDEBUG'
  ]
)

# Summary
summary({
  'prefix' : get_option('prefix'),
  'bindir' : get_option('bindir'),
  'C compiler' : meson.get_compiler('c').get_id(),
  'C standard' : get_option('c_std'),
  'Optimization' : get_option('optimization'),
  'Debug' : get_option('debug'),
}, section : 'Configuration')
