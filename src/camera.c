#include "camera.h"

#include <stdlib.h> /* malloc(), NULL */

Camera2D *camera_init(Vector2 target, Vector2 offset, float rotation,
                      float zoom)
{
    Camera2D *camera = (Camera2D *)malloc(sizeof(Camera2D));

    if (camera == NULL) return NULL;

    camera->target = target;
    camera->offset = offset;
    camera->rotation = rotation;
    camera->zoom = zoom;

    return camera;
}

void camera_update(Camera2D *camera, Vector2 target)
{
    camera->target = target;
}
