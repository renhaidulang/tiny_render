project('tiny_render', 'c',
  version : '0.1',
  default_options : ['warning_level=3'])

exe = executable('tiny_render',
           'main.c',
           'tga_image.c',
           install : true)

test_exe = executable('opt_test',
           'test.c',
           'tga_image.c',
           cpp_args : ['-O3', '-Wno-narrowing'],
           install : false)
