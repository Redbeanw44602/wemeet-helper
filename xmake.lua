add_rules('mode.debug', 'mode.release')

add_requires('dobby')

set_allowedplats('linux')
set_allowedarchs('x86_64')

set_warnings('all', 'extra')
set_languages('c++23')

target('wemeet-helper')
    set_kind('shared')
    set_basename('helper')
    add_files('src/**.cpp')
    add_packages('dobby')
    add_includedirs('src')
