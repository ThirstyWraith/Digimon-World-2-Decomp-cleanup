#ifndef STAG3500_CAMERA_H
#define STAG3500_CAMERA_H

/* Functions src/stag3500/camera.c defines. */
int Stg35_CamEaseStep(int arg0, int arg1);
void Stg35_CamEaseToward(Stg35CamWork *w, int *t);
void Stg35_CameraUpdate(Actor *arg0);
void Stg35_CameraDraw(Actor *arg0);
void Stg35_SetCameraShot(int arg0);

#endif /* STAG3500_CAMERA_H */
