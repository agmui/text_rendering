project('text_rendering', 'c',
        version : '1.0.0',
        default_options : ['warning_level=3', 'c_std=c23'],
)

# TODO: check if compiler has __builtin_bswap32(n) or _byteswap_ulong

#imgui_docking = dependency('imgui-docking')
#raylib_proj = subproject('raylib')
#raylib_dep = raylib_proj.get_variable('raylib_dep')
raylib = dependency('raylib')
cc = meson.get_compiler('c')
m_dep = cc.find_library('m', required : false) # reqired by raylib


lib = library('text_rendering_lib', ['lib/table.c', 'lib/font.c', 'lib/head.c', 'lib/maxp.c', 'lib/glyf.c',
                                     'lib/cmap.c', 'lib/loca.c', 'lib/hhea.c', 'lib/hmtx.c', 'lib/rendering/bezier.c',
                                     'lib/rendering/ray_bezier_intersection.c'],
              dependencies : [m_dep]
)

ttf_search = executable('ttf-search', ['demos/ttf-search/main.c'],
                        link_with : lib,
                        dependencies : [m_dep, raylib],
                        install : true)

glyf_debug = executable('glyf-debug', ['demos/glyf-debug/main.c'],
                            link_with : lib,
                            dependencies : [m_dep, raylib],
                            install : true)

string_preview = executable('string-preview', ['demos/string-preview/main.c'],
                            link_with : lib,
                            dependencies : [m_dep, raylib],
                            install : true)
table_preview = executable('table-preview', ['demos/table-preview/main.c'],
                           link_with : lib,
                           dependencies : [m_dep, raylib],
                           install : true)

texture2ppm = executable('texture2ppm', ['demos/texture2ppm/main.c'],
                         link_with : lib,
                         dependencies : [m_dep],
                         install : true)

test('test', ttf_search)