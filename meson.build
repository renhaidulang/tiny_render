project('tiny_render', 'c',
  version : '0.1',
  default_options : ['warning_level=3'])

# 将源代码文件列表提取到变量中
core_sources = [
  'main.c',
  'tga_image.c',
  'model.c'
]

exe = executable('tiny_render',
           core_sources,
           install : true)
