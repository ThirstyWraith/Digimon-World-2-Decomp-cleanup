#ifndef STAG3000_CAMERA_H
#define STAG3000_CAMERA_H

/* Functions src/stag3000/camera.c defines. */
int Stg30_CamEaseStep(int a, int b);
void Stg30_CamEaseToward(Stg30CamWork *w, Stg30CamGoal *g);
void Stg30_CameraUpdate(Actor *arg0);
void Stg30_CameraDraw(Actor *a0);
void Stg30_SetCameraShot(int state);

#endif /* STAG3000_CAMERA_H */
