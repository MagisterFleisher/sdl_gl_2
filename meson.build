project('sdl_gl', 'c')
cc = meson.get_compiler('c')
m_dep = cc.find_library('m', required: false)

if m_dep.found()
  add_project_link_arguments('-lm', language: 'c')
endif
add_project_link_arguments('-g', language: 'c')
#add_project_link_arguments('-fsanitize=address', language: 'c')

sdl2_dep = dependency('sdl2')
sdl2_image_dep = dependency('sdl2_image')
gl_dep = dependency('gl')

executable('sdl_gl', 'main.c', win_subsystem: 'windows', dependencies: [sdl2_dep, sdl2_image_dep, gl_dep])