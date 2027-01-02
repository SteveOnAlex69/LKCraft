# LKCraft

Done:
- Installing OpenGL.
- Figure out how to use it.
- Draw a triangle on the screen.
- Draw 2 triangles on the screen.
- Refactor the code so that it isn't offensive.
- Configure a vertex shader that transform vertices.
- Configure a fragment shader that determine color.
- Making a cube. (gay cube haha)
- Rendering texture.
- Make basic lighting.
- Render many types of block.

- Optimization 1: don't render the faces between two solid block. Benchmarked on drawing 16 x 16 x 3 blocks
    + Before:
        + Number of floats: 82944
        + Number of triangles: 13824
    + After:
        + Number of floats: 12672
        + Number of triangles: 2112
- Optimization 2: use 4 vertices for each face instead of 6. Number of floats dropped down to 8448.
- Make infinite terrain generation, with lazy chunk loading.
- Optimization 3: added frustum culling, improved fps from 250 to 500.
- I don't think adding more optimizations work here. Just drawing the thing takes 500FPS.
- Added: full frustum culling.
- Added: breaking block.
- Added: placing block.
- Added perlin noise generation.
- Adding gui for block item.
- Added transparent block, like leaf.
- Added water, the water between .

To do next:
- Refactor the code (IP)
- Adding gui.
- Add player interaction, like breaking block and placing block.
- Add normal world generation, which is a lot of things.
- Make elaborate lighting.