// Shared.h's static_asserts check struct sizes at compile time; these check member offsets, which
// a size check alone would miss (e.g. two members swapped).
#include "common/Shared.h"

#include <doctest/doctest.h>

#include <cstddef>

TEST_CASE("FrameConstants members sit at their constant buffer offsets") {
    CHECK(offsetof(FrameConstants, viewProjection) == 128);
    CHECK(offsetof(FrameConstants, cameraPosition) == 256);
    CHECK(offsetof(FrameConstants, time) == 268);
    CHECK(offsetof(FrameConstants, renderSize) == 272);
    CHECK(offsetof(FrameConstants, invRenderSize) == 280);
}

TEST_CASE("root constant structs fit in the root signature") {
    CHECK(sizeof(MarchConstants) <= kRootConstantCount * 4);
    CHECK(sizeof(PresentConstants) <= kRootConstantCount * 4);
    CHECK(sizeof(BvhBuildConstants) <= kRootConstantCount * 4);
    CHECK(sizeof(TileConstants) <= kRootConstantCount * 4);
}

TEST_CASE("MarchConstants members sit at their constant buffer offsets") {
    CHECK(offsetof(MarchConstants, maxDistance) == 16);
    CHECK(offsetof(MarchConstants, depthIndex) == 24);
    CHECK(offsetof(MarchConstants, motionVectorsIndex) == 28);
    CHECK(offsetof(MarchConstants, reactiveIndex) == 56);
    CHECK(offsetof(MarchConstants, view) == 32);
    CHECK(offsetof(MarchConstants, skip) == 36);
    CHECK(offsetof(MarchConstants, tilesPerRow) == 44);
    CHECK(offsetof(MarchConstants, sunBakeIndex) == 48);
    CHECK(offsetof(MarchConstants, bakeFirst) == 52);
}

TEST_CASE("MarchConstants members after aoStrength sit at their constant buffer offsets") {
    CHECK(offsetof(MarchConstants, aoStrength) == 60);
    CHECK(offsetof(MarchConstants, pointVisibilityBakeIndex) == 64);
    CHECK(offsetof(MarchConstants, sunShadowSteps) == 68);
    CHECK(offsetof(MarchConstants, pointShadowSteps) == 72);
    CHECK(offsetof(MarchConstants, aoSteps) == 76);
    CHECK(offsetof(MarchConstants, tintBakeIndex) == 80);
    CHECK(offsetof(MarchConstants, seeThrough) == 84);
    CHECK(offsetof(MarchConstants, mirrors) == 88);
    CHECK(offsetof(MarchConstants, mirrorNormalIndex) == 96);
    CHECK(offsetof(MarchConstants, bakeMapUavIndex) == 100);
    CHECK(offsetof(MarchConstants, bakeBricksIndex) == 108);
    CHECK(offsetof(MarchConstants, emittersUavIndex) == 120);
    CHECK(offsetof(MarchConstants, directionalVisibilityBakeIndex) == 124);
    CHECK(sizeof(MarchConstants) == 128);
}

TEST_CASE("acceleration structs match their shader layout") {
    CHECK(offsetof(GpuBvhNode, left) == 12);
    CHECK(offsetof(GpuBvhNode, max) == 16);
    CHECK(offsetof(BvhBuildConstants, centerScale) == 16);
    CHECK(offsetof(BvhBuildConstants, keysIndex) == 32);
    CHECK(offsetof(BvhBuildConstants, sortBlock) == 52);
    CHECK(offsetof(BvhBuildConstants, leavesIndex) == 64);
    CHECK(offsetof(TileConstants, tileCount) == 4);
    CHECK(offsetof(TileConstants, maxDistance) == 12);
    CHECK(offsetof(TileConstants, listSize) == 16);
}

TEST_CASE("FrameConstants scene members sit at their constant buffer offsets") {
    CHECK(offsetof(FrameConstants, sunDirection) == 288);
    CHECK(offsetof(FrameConstants, pixelSpreadAngle) == 316);
    CHECK(offsetof(FrameConstants, objectsIndex) == 328);
    CHECK(offsetof(FrameConstants, skyIndex) == 332);
    CHECK(offsetof(FrameConstants, skyIrradiance) == 336);
    CHECK(offsetof(FrameConstants, background) == 480);
    CHECK(offsetof(FrameConstants, sceneMin) == 496);
    CHECK(offsetof(FrameConstants, sceneMax) == 512);
    CHECK(offsetof(FrameConstants, lightsIndex) == 528);
    CHECK(offsetof(FrameConstants, bvhNodesIndex) == 532);
    CHECK(offsetof(FrameConstants, posesIndex) == 536);
    CHECK(offsetof(FrameConstants, sunVisibilityOrigin) == 544);
    CHECK(offsetof(FrameConstants, sunVisibilityIndex) == 556);
    CHECK(offsetof(FrameConstants, sunShadowStrength) == 572);
    CHECK(offsetof(FrameConstants, staticObjectsIndex) == 576);
    CHECK(offsetof(FrameConstants, dynamicObjectCount) == 588);
    CHECK(offsetof(FrameConstants, unjitteredViewProjection) == 592);
    CHECK(offsetof(FrameConstants, previousViewProjection) == 656);
    CHECK(offsetof(FrameConstants, jitter) == 720);
    CHECK(offsetof(FrameConstants, previousObjectsIndex) == 728);
    CHECK(offsetof(FrameConstants, pointVisibilityIndex) == 732);
    CHECK(offsetof(FrameConstants, shadowObjectsIndex) == 736);
    CHECK(offsetof(FrameConstants, dynamicBvhNodesIndex) == 744);
    CHECK(offsetof(FrameConstants, shadowBvhNodesIndex) == 748);
    CHECK(offsetof(FrameConstants, previousParamsIndex) == 752);
    CHECK(offsetof(FrameConstants, bakeMapIndex) == 760);
    CHECK(offsetof(FrameConstants, bakeAtlasScale) == 768);
    CHECK(offsetof(FrameConstants, directionalLightsIndex) == 784);
    CHECK(offsetof(FrameConstants, emitterGroupCount) == 828);
    CHECK(offsetof(GpuEmitter, radiance) == 32);
    CHECK(offsetof(GpuEmitterGroup, first) == 28);
}

TEST_CASE("scene buffer elements match their shader layout") {
    CHECK(offsetof(GpuObject, rotation) == 16);
    CHECK(offsetof(GpuObject, shape) == 44);
    CHECK(offsetof(GpuObject, materialsOffset) == 60);
    CHECK(offsetof(GpuObject, poseOffset) == 64);
    CHECK(offsetof(GpuObject, jointCount) == 68);
    CHECK(offsetof(GpuObject, materialCount) == 76);
    CHECK(offsetof(GpuObject, part) == 80);
    CHECK(offsetof(GpuObject, object) == 84);
    CHECK(offsetof(GpuObject, paramsChanged) == 88);
    CHECK(offsetof(GpuBoneMatrix, row2) == 32);
    CHECK(offsetof(GpuMaterial, emissive) == 16);
    CHECK(offsetof(GpuMaterial, roughness) == 36);
    CHECK(offsetof(GpuMaterial, ormTexture) == 40);
    CHECK(offsetof(GpuMaterial, normalTexture) == 44);
    CHECK(offsetof(GpuLight, bulbRadius) == 28);
}
