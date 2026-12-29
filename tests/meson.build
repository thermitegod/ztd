build_root = meson.project_build_root()
source_root = meson.project_source_root()

incdir = include_directories('src')

## compiler stuff

cc = meson.get_compiler('c')
cpp = meson.get_compiler('cpp')

# message(cc.get_id())
# message(cpp.get_id())

flags = []

if get_option('buildtype') == 'debug' or get_option('buildtype') == 'debugoptimized'
    flags += cpp.get_supported_arguments([
        '-ggdb3',
        '-pedantic',
        '-pedantic-errors',
        '-fno-omit-frame-pointer',
        '-mno-omit-leaf-frame-pointer',
        '-fasynchronous-unwind-tables',
        # '-ftime-trace',
        # '-fsave-optimization-record',

        # '-Werror',
        '-Wfatal-errors',
    ])
endif

if get_option('buildtype') == 'release'
    flags += cpp.get_supported_arguments([])
endif

# Default
flags += cpp.get_supported_arguments([
    '-fno-ext-dce',

    '-finput-charset=UTF-8',
    '-fexec-charset=UTF-8',

    '-fno-delete-null-pointer-checks',
    '-fno-strict-overflow',

    '-ftrivial-auto-var-init=zero',
    '-fzero-init-padding-bits=all',
])

# Warnings
flags += cpp.get_supported_arguments([
    '-Walloca',
    '-Walloc-zero',
    '-Warray-bounds=2',
    '-Warray-compare',
    '-Wattribute-alias=2',
    '-Wbidi-chars=any',
    '-Wcast-align',
    '-Wcast-qual',
    '-Wchar-subscripts',
    '-Wcomment',
    '-Wconversion',
    '-Wdate-time',
    '-Wdisabled-optimization',
    '-Wdouble-promotion',
    '-Wduplicated-branches',
    '-Wduplicated-cond',
    '-Wextra-semi',
    # '-Wfloat-equal',
    '-Wignored-qualifiers',
    '-Wimplicit-fallthrough',
    '-Wimport',
    '-Winit-self',
    '-Wint-conversion',
    '-Wmissing-field-initializers',
    '-Wmissing-format-attribute',
    '-Wmissing-include-dirs',
    '-Wmissing-noreturn',
    '-Wnon-virtual-dtor',
    '-Wnull-dereference',
    '-Wold-style-cast',
    '-Woverloaded-virtual',
    '-Wparentheses',
    '-Wpointer-arith',
    '-Wsequence-point',
    '-Wshadow',
    '-Wsign-compare',
    '-Wsign-conversion',
    '-Wstack-protector',
    '-Wstrict-aliasing',
    '-Wstring-compare',
    '-Wstringop-overflow=4',
    '-Wswitch',
    '-Wswitch-enum',
    '-Wtrampolines',
    '-Wtrigraphs',
    '-Wundef',
    '-Wuninitialized',
    '-Wunknown-pragmas',
    '-Wunreachable-code',
    '-Wunused',
    '-Wunused-function',
    '-Wunused-label',
    '-Wunused-macros',
    '-Wunused-parameter',
    '-Wunused-result',
    '-Wunused-value',
    '-Wunused-variable',
    '-Wvariadic-macros',
    '-Wvla',
    '-Wwrite-strings',
    '-Wzero-length-bounds',
])

# Disabled Warnings
flags += cpp.get_supported_arguments([])

# Disabled GCC Warnings
if cpp.get_id() == 'gcc'
    flags += cpp.get_supported_arguments([])
endif

# Disabled Clang Warnings
if cpp.get_id() == 'clang'
    flags += cpp.get_supported_arguments([])
endif

# Linker

link_flags = []
link_flags += cpp.get_supported_link_arguments([
    '-Wl,-O1',
    '-Wl,--as-needed',
    '-Wl,--sort-common',
    '-Wl,-z,relro',
    '-Wl,-z,now',
    '-Wl,-z,pack-relative-relocs',
    '-Wl,-z,noexecstack',
    '-Wl,-z,defs',
])

add_global_arguments(flags, language: ['c', 'cpp'])
add_global_link_arguments(link_flags, language: ['c', 'cpp'])

## dependencies

catch2_dep = dependency('catch2-with-main', required : true)

## preprocessor

preprocessor = []

if get_option('buildtype') == 'debug'
    preprocessor += '-D_GLIBCXX_DEBUG'
endif

if get_option('unportable')
    preprocessor += '-DNON_PORTABLE_TESTS'
endif

foreach a : preprocessor
    add_project_arguments(a, language : ['c', 'cpp'])
endforeach

## Source files

sources = files(
    #base
    'src/base/divmod.cxx',
    'src/base/from-string.cxx',
    # 'src/base/fuse.cxx',
    'src/base/random.cxx',
    'src/base/smart-cache.cxx',
    'src/base/static-map.cxx',
    'src/base/string-random.cxx',
    'src/base/types.cxx',
    'src/base/version.cxx',

    # sys
    'src/sys/group.cxx',
    'src/sys/listmount.cxx',
    'src/sys/passwd.cxx',
    'src/sys/stat.cxx',
    'src/sys/statmount.cxx',
    'src/sys/statvfs.cxx',

    # stopwatch
    'src/stopwatch/deadline.cxx',
    'src/stopwatch/scoped-stopwatch.cxx',
    'src/stopwatch/stopwatch.cxx',
    'src/stopwatch/clock/manual.cxx',

    # string
    'src/string/ascii.cxx',

    # python string
    'src/string/python/ascii.cxx',
    'src/string/python/case.cxx',
    'src/string/python/count.cxx',
    'src/string/python/justify.cxx',
    'src/string/python/partition.cxx',
    'src/string/python/split.cxx',
    'src/string/python/strip.cxx',
    'src/string/python/transform.cxx',
    'src/string/python/unicode.cxx',
    'src/string/python/whitespace.cxx',

    # rust like string
    'src/string/rust/case.cxx',
    'src/string/rust/match.cxx',
    'src/string/rust/pattern.cxx',
    'src/string/rust/split.cxx',
    'src/string/rust/strip.cxx',
    'src/string/rust/transform.cxx',

    # byte
    'src/byte/byte.cxx',
    'src/byte/literals.cxx',
)

sources_integer = files(
    'src/types/builtin-concepts.cxx',
    'src/types/custom-types.cxx',
    'src/types/integer/extra/glaze.cxx',
    'src/types/integer/accessors.cxx',
    'src/types/integer/assignment.cxx',
    'src/types/integer/cast.cxx',
    'src/types/integer/comparison.cxx',
    'src/types/integer/constants.cxx',
    'src/types/integer/constructor.cxx',
    'src/types/integer/deleted.cxx',
    'src/types/integer/exhaustive.cxx',
    'src/types/integer/functions.cxx',
    'src/types/integer/functions-bits.cxx',
    'src/types/integer/functions-checked.cxx',
    'src/types/integer/functions-generic.cxx',
    'src/types/integer/functions-overflowing.cxx',
    'src/types/integer/functions-saturating.cxx',
    'src/types/integer/functions-strict.cxx',
    'src/types/integer/functions-unchecked.cxx',
    'src/types/integer/functions-wrapping.cxx',
    'src/types/integer/increment.cxx',
    'src/types/integer/literals.cxx',
    'src/types/integer/operators-arithmetic.cxx',
    'src/types/integer/operators-bitwise.cxx',
    'src/types/integer/panic.cxx',
    'src/types/integer/specializations.cxx',
    'src/types/integer/type-traits.cxx',
    'src/types/integer/unary.cxx',
)

## Build

test_suite = build_target(
    'test_suite',
    sources: sources,
    target_type: 'executable',
    include_directories: incdir,
    install : false,
    dependencies: [
        catch2_dep,
        ztd_dep,
    ],
)

test_suite_strict = build_target(
    'test_suite_strict',
    sources: sources_integer,
    target_type: 'executable',
    include_directories: incdir,
    cpp_args: [
        '-DZTD_DEFAULT_MATH_MODE=1',
    ],
    install: false,
    dependencies: [
        catch2_dep,
        ztd_dep,
    ],
)

test_suite_wrapping = build_target(
    'test_suite_wrapping',
    sources: sources_integer,
    target_type: 'executable',
    include_directories: incdir,
    cpp_args: [
        '-DZTD_DEFAULT_MATH_MODE=2',
    ],
    install: false,
    dependencies: [
        catch2_dep,
        ztd_dep,
    ],
)

test('ZTD Test Suite Basic', test_suite)
test('ZTD Test Suite Integer Strict', test_suite_strict)
test('ZTD Test Suite Integer Wrapping', test_suite_wrapping)
