# C text renderer

> Originally inspired by [Sebastian Lague's video](https://www.youtube.com/watch?v=SO83KQuuZvg)

![comic_sans_demo](./pics/comic_sans_demo.png)
![glyf_debug_demo](./pics/glyf_debug_demo.png)

## Building

installing meson:
```bash
sudo apt-get install python3 ninja-build meson
```
building project:
```bash
meson setup builddir --buildtype=release
cd builddir
meson compile
```

## Running

```bash
./texture2ppm ../fonts/comic.ttf 
```

![comic_sans_demo](./pics/comic_sans_demo.png)

```bash
./glyf-debug ../fonts/JetBrainsMonoNerdFontMono-Bold.ttf  
```

![glyf_debug_demo](./pics/glyf_debug_demo.png)

```bash
./string-preview -c 0:1471 ../fonts/JetBrainsMono-Bold.ttf      
```

![string_preview_demo](pics/string_preview_demo.png)

```bash
./table-preview -c 35:123 ../fonts/JetBrainsMonoNerdFontMono-Bold.ttf
```

![table_preview_demo](./pics/table_preview_demo.png)

```bash
./ttf-search ../fonts/times.ttf
```

![ttf_search_demo](./pics/ttf_search_demo.png)


---

# TODO:
* idk find font that shows lenny
* make multi threaded
* fix incorrect winding direction bug

