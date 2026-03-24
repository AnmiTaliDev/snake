project('snake', 'c',
  version: '0.1',
  default_options: ['warning_level=3', 'c_std=c99'])

cc         = meson.get_compiler('c')
raylib_dep = dependency('raylib')
intl_dep   = cc.find_library('intl', required: false)
fc_dep     = dependency('fontconfig', required: false)
python3    = find_program('python3')
msgfmt     = find_program('msgfmt', required: true)

inc = include_directories('include')

# LOCALEDIR: during debug builds point into the build tree so the binary can
# find translations without installing.  Release builds use the real prefix.
if get_option('buildtype') == 'debug'
  localedir = meson.project_build_root() / 'locale'
else
  localedir = get_option('prefix') / get_option('localedir')
endif

add_project_arguments('-DLOCALEDIR="' + localedir + '"', language: 'c')

sources = [
  'src/main.c',
  'src/game.c',
  'src/snake.c',
  'src/food.c',
  'src/menu.c',
  'src/lang.c',
]

if fc_dep.found()
  add_project_arguments('-DHAVE_FONTCONFIG', language: 'c')
endif

executable('snake',
  sources,
  include_directories: inc,
  dependencies: [raylib_dep, intl_dep, fc_dep],
  install: true)

# Compile each .po file and place the .mo where gettext expects it.
foreach lang : ['ru']
  mo = custom_target(lang + '_mo',
    input:        'po/' + lang + '.po',
    output:       lang + '.mo',
    command:      [msgfmt, '-o', '@OUTPUT@', '@INPUT@'],
    build_by_default: true,
    install:      true,
    install_dir:  get_option('prefix') / get_option('localedir') / lang / 'LC_MESSAGES',
  )

  # Mirror the .mo into build/locale/<lang>/LC_MESSAGES/snake.mo for debug runs.
  custom_target(lang + '_dev_locale',
    input:   mo,
    output:  lang + '_dev.stamp',
    command: [python3, files('scripts/copy_mo.py'),
              '@INPUT@', meson.project_build_root() / 'locale', lang, '@OUTPUT@'],
    build_by_default: true,
  )
endforeach
