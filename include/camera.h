#ifndef CAMERA_H
#define CAMERA_H

#include "shared.h"

Camera2D *camera_init(Vector2 target, Vector2 offset, float rotation,
                      float zoom);
void camera_update(Camera2D *camera, Vector2 target);

#endif /* CAMERA_H */
