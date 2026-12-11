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
    CHECK(offsetof(MarchConstants, view) == 32);
    CHECK(offsetof(MarchConstants, skip) == 36);
    CHECK(offsetof(MarchConstants, tilesPerRow) == 44);
    CHECK(offsetof(MarchConstants, reactiveIndex) == 48);
}

TEST_CASE("MarchConstants members after aoStrength sit at their constant buffer offsets") {
    CHECK(offsetof(MarchConstants, aoStrength) == 52);
    CHECK(offsetof(MarchConstants, sunShadowSteps) == 56);
    CHECK(offsetof(MarchConstants, pointShadowSteps) == 60);
    CHECK(offsetof(MarchConstants, aoSteps) == 64);
    CHECK(offsetof(MarchConstants, seeThrough) == 68);
    CHECK(offsetof(MarchConstants, mirrors) == 72);
    CHECK(offsetof(MarchConstants, mirrorNormalIndex) == 80);
    CHECK(offsetof(MarchConstants, objectIdIndex) == 84);
    CHECK(sizeof(MarchConstants) == 96);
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
    CHECK(offsetof(FrameConstants, sunShadowStrength) == 544);
    CHECK(offsetof(FrameConstants, dynamicObjectCount) == 552);
    CHECK(offsetof(FrameConstants, shadowObjectsIndex) == 556);
    CHECK(offsetof(FrameConstants, dynamicBvhNodesIndex) == 564);
    CHECK(offsetof(FrameConstants, previousParamsIndex) == 572);
    CHECK(offsetof(FrameConstants, unjitteredViewProjection) == 576);
    CHECK(offsetof(FrameConstants, previousViewProjection) == 640);
    CHECK(offsetof(FrameConstants, jitter) == 704);
    CHECK(offsetof(FrameConstants, previousObjectsIndex) == 712);
    CHECK(offsetof(FrameConstants, directionalLightsIndex) == 716);
    CHECK(offsetof(FrameConstants, directionalLightCount) == 720);
    CHECK(offsetof(FrameConstants, materialTexturesIndex) == 724);
    CHECK(sizeof(FrameConstants) == 736);
}

TEST_CASE("scene buffer elements match their shader layout") {
    CHECK(offsetof(GpuObject, rotation) == 16);
    CHECK(offsetof(GpuObject, callable) == 44);
    CHECK(offsetof(GpuObject, materialsOffset) == 60);
    CHECK(offsetof(GpuObject, poseOffset) == 64);
    CHECK(offsetof(GpuObject, jointCount) == 68);
    CHECK(offsetof(GpuObject, materialCount) == 76);
    CHECK(offsetof(GpuObject, part) == 80);
    CHECK(offsetof(GpuObject, object) == 84);
    CHECK(offsetof(GpuObject, paramsChanged) == 88);
    CHECK(offsetof(GpuObject, refineHits) == 96);
    CHECK(offsetof(GpuBoneMatrix, row2) == 32);
    CHECK(offsetof(GpuMaterial, emissive) == 16);
    CHECK(offsetof(GpuMaterial, roughness) == 36);
    CHECK(offsetof(GpuMaterial, procedural) == 44);
    CHECK(offsetof(GpuMaterial, transmission) == 48);
    CHECK(offsetof(GpuMaterial, edgeRadius) == 68);
    CHECK(offsetof(GpuMaterial, callable) == 72);
    CHECK(offsetof(GpuLight, bulbRadius) == 28);
}
