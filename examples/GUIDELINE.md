# Guidelines for agents that are building a new scene

- Avoid creating sparse objects. An object's box should be mostly filled: things far apart (trees across a garden) are separate objects or small clusters, never one object spread over the map.
- Performance budget: 120 FPS at 2560 x 1920 with DLSS on, on the RTX 4070.
- Ask follow-up questions until you have a clear idea of what to build. This includes layout, shapes, collision shapes, materials, image textures, environment, lighting, environment and animation.
- Work in quick sessions, spend at most a few minutes each iteration. Do not test the scene by yourself unless the user asks for it. 
- Ask for feedback after each iteration. Continue working until the user says it's complete.