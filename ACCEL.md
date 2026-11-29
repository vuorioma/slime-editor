# Shape-level acceleration

Implement a sparse bricks acceleration for static shapes.

Add a toggle to the gui "Bake geometry" and another toggle "Display baked geometry". 

### Storage: sparse bricks

- Each LOD of a piece is a coarse grid of cells over the piece's box. Each cell holds either a brick index or a
  conservative distance (the field's minimum over the cell, less its error).
- Bricks hold 8³ voxels plus a one-voxel apron, so trilinear filtering needs no neighbors. They are stored only
  where the band |d| < band crosses the cell, in one 3D texture atlas shared by the scene. Distances are 8-bit,
  normalized to the band. Use 16-bit only if 8 bits band visibly.
- Baked on the GPU at load and on hot reload: a compute pass per piece calls `mapDist` per voxel, and for the
  band only.

### LODs

- Each level halves the voxel count per axis, down to one brick per piece. A ray picks its level by its cone's
  footprint at t, the pixel's size there, like a texture mip.
- **Primary rays:** step with the level whose voxel is at most the footprint. When the baked distance falls under
  about two voxels plus the level's error, switch to the analytic shape of that one piece. A few steps finish it,
  then come the normal (`mapGradient`) and the material (`mapMaterial`), as now.
- **When the voxel is smaller than the pixel:** a far Object, or a coarse quality setting. The baked level alone is
  accurate enough to stop on. The normal is the tetrahedral gradient of the field (four fetches). The material is
  still analytic, once at the hit: a far Object covers few pixels.
- **Shadow rays and occlusion samples:** a coarse level only, never the analytic shape. Soft shadows and AO are
  blurry by nature. This makes the live sun shadow of movable Objects affordable again, so it returns, and the
  live point-light shadows get cheaper too.
