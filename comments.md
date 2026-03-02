# House  2/2

13.10.2025 11:40:22 OK

# Colors 5/5

13.10.2025 11:41:17 OK

# Indices 5/5

13.10.2025 11:43:04 OK

# Uniforms 8/8

13.10.2025 11:50:18 OK
Ale bufory uniform nie są częścią stanu Vertex Array Object, więc bindowanie ich wewnątrz nic nie da (chyba). 

# PVM 5/5

3.11.2025 10:49:42 OK

# Pyramid 3/3

12.11.2025 10:15:51 OK

# Resize 8/8

12.11.2025 10:17:11 OK

# Zoom 10/10

17.11.2025 13:48:10 OK

# Camera movement 15/15

24.11.2025 10:34:06 OK

# Mesh 12/12

1.12.2025 10:25:53 OK

# Kd material 20/20

8.12.2025 11:02:18 OK

# Textures 15/15

12.01.2026 11:07:11 OK

15.12.2025 11:06:21
Zmienili Państwo wygląd piramidy. 

# OBJ reader 5/5

12.01.2026 11:07:36 OK 

# Diffuse 25/25

22.01.2026 14:14:11 OK

# Specular 10/12

2.03.2026 11:20:06 OK

14.02.2026 15:35:33
W metodzie bind BlinnPhongMaterial use_vertex_color jest przesyłane z tym samym ofsetem i nadpisuje Ns_. 
W shaderze czlon specular powinien być jeszcze mnożony przez diffuse.
