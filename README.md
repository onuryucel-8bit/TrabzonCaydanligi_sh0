07.12.2026 hee simdi aklima geldi stb yerine sdl_image kullanilabilir neyse

30.11.2026 isiklari kalitimsal ayirmak pek mantikli gozukmuyor
su daha iyi olabilir ve isiklar size_t id eklenmesi

LightManager
{
	std::vector<PointLight> list1;
	std::vector<SpotLight> list2;
	...

	get/set();
}

21.11.2026 

bu fonsiyon icersindeki model yukleme fonksiyon parametresinde hata varmis
loadObj(modeller[currentItemIndex]);


```cpp
drawImgui();

	//secilen objenin indeksini al
	if (ImGui::Selectable(modeller[n].c_str(), is_selected))
	{
		currentItemIndex = n;

		std::vector<Vertex> vertices = loadObj(modeller[currentItemIndex]);
		mesh.updateVBO(vertices);                
	}
```

20.11.2026 isigi duzelttim derinlik icin sdl_init yapmak lazimmis derinligi 32 bite cektim iyi gibi

10.11.2026 imgui cmake sdl-glfw icin ayar eklendi varsayilan olarak sdl-imgui bagliyor

02.11.2026 70~60fps sponza simdilik yeterli

01.11.2026 sdl image vcpkg kurulum kisminda yok...

```
# png, jpg varsayilan paket icinde gelmiyor. ayri ayri indirmek gerekiyor

# cekirdek
# vcpkg install sdl3-image
# png, jpg
# vcpkg install sdl3-image[jpeg,png]:x64-windows" --recurse

# https://www.youtube.com/watch?v=v3tNrSaBAV4&t=220s
# https://vcpkg.link/ports/sdl3-image 
find_package(SDL3_image CONFIG REQUIRED)
```


26.10.2026  ...kaplamalarda standart1x1 kupunu kullan diğerlerinin uv koordinatlari tam oturmuyor

07.09.2026 
```
		   | spdlog eklendi
		   | anasinin ceyizlik duduklu tencerisinde asfalt pisirip anasinin koy evine asfalt cektigim 
		   | BLENDER i .obj dosyasinin disari atarken UV koordinatinin sifir noktasi sol alt tarafmis
		   |		   
		   |    .-----------.(uv)(1,1)
		   |    |		    |
		   |    |			|
		   |	|			|
		   |	.-----------.
		   |  (u,v)(0,0)
```

06.09.2026 | magic_enum kullanilmadiysa projeden cikart (eklenme sebebi std::cout << "format" << SDL_GetPixelFormatName(surface->format) << "\n";)
			 SDL in bunun icin fonksiyonu varmis

05.09.2026 | 13-| Kaplamalar, ara deger hesaplamasi ile iliskili fonskiyonlar ve yazilar ekle

04.09.2026 | 13-| Kaplama kismi icin SDL3_image eklendi, tiny_objloader.h eklendi

02.09.2026 | 12-| OBJ yukleme bolumune tracy kurulumunu anlatan yazi ekle

24.08.2026 | donen ucgen basligi icine tasima, olcekleme vektorleri ve bunlarin matrise donusumunu yaz

23.08.2026 | donen ucgen kismina donusum ile iliskili kod ornegi ekle ve README.md kismina duzeltme/ekleme yapilmasi gerekiyor

01.07.2026 | brensham algoritmasini ekle

21.06.2026 | ...ne yazdigimi hatirlamayi birak cmake list poh gibi projeyi bastan yazmak gerekiyor(gui.cpp/h gibi o gun iyi fikirmis gibi gozuken sacmaliklari duzeltmem gerekiyor)




<h2>Amaç</h2> 
31.10.2026
Grafik programla ile iliskili seyleri Turkceye cevirmeye evrildi is

- Bolum-0 yazilim tabanli goruntuleme
- Bolum-1 OpenGL
- Bolum-2 ShaderToy

- Logisim ile ekran karti yapimi
- Raycasting
- Raytracing
- voxel comanche rendering 

----------------
software renderer(yazılım tabanlı çizim) denilen zamazingoyu Türkçeye çevirmektir

...ne oldugunu acikla, half-life/quake/ eski oyunlardan ornekler yaz suraya



![kup](resimler/kup.gif)

![donenElma](resimler/donenElma.gif)

![sahne](resimler/sahne.png)

![kaplama](resimler/kaplama.gif)

<h2> </h2>

- [x] 00-Proje  
- [x] 01-SDL kurulumu
- [x] 02-Temel yapi
- [x] 03-Piksel Cizimleri
- [x] 04-Cizgi Algoritmalari
- [x] 05-Temel Cizimler ve Yapi Guncellemesi
- [x] 06-Vektorler
- [x] 07-Donen Seyler
- [x] 08-Imgui
- [x] 09-Perspektif ve Nokta Bulutu
- [x] 10-Kup Cizimi
- [x] 11-Dolu Ucgen Cizimi
- [x] 12-OBJ dosyasi
- [x] 13-Isik
- [x] 14-Derinlik
- [ ] 15-Delta-t (update(dt))
- [ ] 16-Kirpmalar (Frustum Culling)

- bolum 2?

- [ ] 13-ObjLoader
- [ ] 14-Arka Yuzey Elemesi(Backface Culling)
- [ ] 15-Ici Dolu Ucgen Cizimi
- [ ] 16-Derinlik
- [ ] 17-Renkli Kup(Materyaller)
- [ ] 18-OpenGL ile Basit Cizimler
- [ ] 19-Isik
- [ ] 20-Kamera



- [ ] 12-ShaderToy ?
- [ ] 11-ImguiV0.2 (cmake guncelleme)
- [ ] 18-GLM
- [ ] 19-Kaplamalar


<h2> Eklenilecek | Duzeltilecek Basliklar</h2>

- Butun cmake dosyalari DINAMIK baglanti yapmis STATIK baglamayi unutmusum...(Bolum-0 cmake dosyalari duzeltildi)

- kodlari kontrol et gereksiz kisimlari cikart
- baku/ dosyalarini atmayi unutma
- 06-Vektorler ornek ekle
- Yazim hatalarini duzelt
- 00-Proje/Linux kismi eksik
- 04-Cizgi Algoritmalari/ diger algoritmalari ekle

<h2>kaynakca</h2>

| Link | Ne icin Kullandim |
|----------|----------|
| [learnOpenGL](https://learnopengl.com/Introduction)      						 | OpenGL| 
| [Ayhan Kayar](https://www.youtube.com/watch?v=_MhmHNbnhSs&list=PLIM5iw4GHbNW2nleNK5XIvyhZzGiaiBfp) | OpenGL |
| [TinyRenderer](https://github.com/ssloy/tinyrenderer)    						 | Yazilimsal goruntuleme |
| [Pikuma 3D](https://pikuma.com/courses/learn-3d-computer-graphics-programming) | Yazilimsal goruntuleme|
| [Dr.Vlasanek](https://www.youtube.com/@Dr.Vlasanek) 							 | Yazilimsal goruntuleme |
| [An introduction to Shader Art Coding](https://www.youtube.com/watch?v=f4s1h2YETNY&t=175s) | Shader |
| [programmingcreatively](https://www.programmingcreatively.com/opengl-tutorial-1-qs.php)    | OpenGL |
| [cosmiclearn](https://www.cosmiclearn.com/opengl/index.php) 						         | OpenGL |
| [Jamie King](https://www.youtube.com/watch?v=6c1QYZAEP2M&list=PLRwVmtr-pp06qT6ckboaOhnm9FxmzHpbY) | OpenGL |
| [rastertek](https://www.rastertek.com/tutindex.html) 										 | OpenGL |
| [LucianCiobanu](https://www.youtube.com/@LucianCiobanu)						 | Yazilimsal goruntuleme|
| [inspirnathan](https://inspirnathan.com/posts/47-shadertoy-tutorial-part-1/)				 | Shader |
| [webgl2fundamentals](https://webgl2fundamentals.org)														 | "OpenGL" |
| [ThinMatrix](https://www.youtube.com/watch?v=VS8wlS9hF8E&list=PLRIWtICgwaX0u7Rf9zkZhLoLuZVfUksDP) | OpenGL |
| [Comprehensive Guide to SIMD in C++](https://gist.github.com/MangaD/1fad63756ad8c946ce01dd1d52eff173) | Yazilimsal goruntuleme/optimizasyon|
| [Ogre3D](https://github.com/OGRECave/ogre/tree/master) | OpenGL soyutlama yapisi icin |
| [GhostDevLab](https://www.youtube.com/@GhostDevLab) | Yazilimsal goruntuleme|
| [Rendering a 3D thing totally from scratch](https://www.youtube.com/watch?v=qSrGbVxCYeo&list=WL&index=6&t=505s) | Yazilimsal goruntuleme|
| [scratchapixel](https://www.scratchapixel.com) | Yazilimsal goruntuleme|
| [olive.c](https://www.youtube.com/watch?v=LmQKZmQh1ZQ&list=PLpM-Dvs8t0Va-Gb0Dp4d9t8yvNFHaKH6N) | Yazilimsal goruntuleme
| [natethegreat2525](https://natethegreat2525.github.io/projects/software_renderer/main/) | Yazilimsal goruntuleme |
| [How to make a 3D Renderer [Explained Simply]](https://www.youtube.com/watch?v=nvWDgBGcAIM)| Yazilimsal goruntuleme|
| [Software Renderer Projesi](https://www.youtube.com/watch?v=qRdjl7oj9Mo)| Yazilimsal goruntuleme|
| [Computer Graphics from Scratch](https://gabrielgambetta.com/computer-graphics-from-scratch/) | Yazilimsal goruntuleme|
| [plaut](https://plaut.github.io/fisheye_tutorial/)| Yazilimsal goruntuleme|
| [javidx9/Code-It-Yourself! 3D Graphics Engine](https://www.youtube.com/watch?v=ih20l3pJoeU&t=970s)| Yazilimsal goruntuleme|
| [Guard-band_clipping](https://en.wikipedia.org/wiki/Guard-band_clipping)| Yazilimsal goruntuleme|
| [The Math of Computer Graphics - TEXTURES and SAMPLERS](https://www.youtube.com/watch?v=DuQDx0ZIxa8)| Yazilimsal goruntuleme|
| [In Video Games, The Player Never Moves](https://www.youtube.com/watch?v=wiYTxjJjfxs)| Yazilimsal goruntuleme|
|[Interpolation, Color, and Barycentric Coordinates](https://www.youtube.com/watch?v=y2sNnI4NrDc) | Yazilimsal goruntuleme|
|[How to make a Graphic Accelerator (AKA a 1980s GPU) from scratch](https://www.youtube.com/watch?v=p5QsaBWuUnY)| Ekran karti |
|[back-face-detection-method](https://www.geeksforgeeks.org/dsa/back-face-detection-method/)| Yazilimsal goruntuleme|
|[thebennybox/3D Software Rendering Tutorial](https://www.youtube.com/watch?v=Y_vvC2G7vRo&list=PLEETnX-uPtBUbVOok816vTl1K9vV1GgH5)| Yazilimsal goruntuleme|
|[OpenGL4-Tutorials](https://sibras.github.io/OpenGL4-Tutorials/docs/Tutorials/01-Tutorial1/)| OpenGL|
|[ahbejarano_lwjglgamedev](https://ahbejarano.gitbook.io/lwjglgamedev)| OpenGL|