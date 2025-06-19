# Camera Notes

## defining the camera in opnegl
- to define a camera we needs its 
1. position in world space
2. the direction its looking
3. a vector pointing to the right 
4. a vector pointing upwards from the camera
- we are creating a coordinate ssytem with 3 perpindiculare unit axis

### Camera Position
- defined by a vector in world space that points to the camera position
    - positive z axis points out of the screen towards you

### Camera direction (z axis)
- the next vector is the direction that the camera is pointing 
- this is obtained by subtracting the camera position vector from the location you want it to point
    - i.e. if you wamt the camera to point at the origin find the difference of the cmaera position 
    and the origin
glm::vec3 cameraTarget = glm ::vec3(0.0f, 0.0f, 0.0f);
glm::vec3 cameraDirection = glm::normalize(cameraPos - cameraTarget);

### Right axis (x axis)
- the next vector we need is the right vector
- we obtain this by first specifying the up vector in world space. then we do the cross product of the 
up vector and the diection vector
glm::vec3 up = glm:::vec3(0.0f, 1.0f, 0.0f):
glm::vec3 cameraRight = glm::normalize(glm::cross(up, cameraDirection));

### Up axis (y axis)
- now that we have both the cameras x and z axis all we have to do is take the cross product to get y
glm::vec3 camerUp = glm::cross(cameraDirection, cameraRight);

## Look At


