#include <camera/camera.h>

const float far_frustrum = 30000.f;
// constructor with vectors
// the operation done after the ':' assign the attributes of the camera class
Camera::Camera(glm::vec3 position, glm::vec3 up, float yaw, float pitch) : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), Zoom(ZOOM)
{
    Position = position;
    WorldUp = up;
    Yaw = yaw;
    Pitch = pitch;
    updateCameraVectors();
}
// constructor with scalar values
Camera::Camera(float posX, float posY, float posZ, float upX, float upY, float upZ, float yaw, float pitch) : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), Zoom(ZOOM)
{
    Position = glm::vec3(posX, posY, posZ);
    WorldUp = glm::vec3(upX, upY, upZ);
    Yaw = yaw;
    Pitch = pitch;
    updateCameraVectors();
}

// returns the view matrix calculated using Euler Angles and the LookAt Matrix
glm::mat4 Camera::GetViewMatrix()
{
    return glm::lookAt(Position, Position + Front, Up);
}

//prjection matrix getters and setters
void Camera::setProjectionMat(unsigned int width, unsigned int height)
{
    Projection = glm::perspective(glm::radians(45.0f), static_cast<float>(width) / static_cast<float>(height), 0.1f, far_frustrum);;
}

glm::mat4 Camera::getProjectionMat()
{
    return Projection;
}

// calculates the front vector from the Camera's (updated) Euler Angles
void Camera::updateCameraVectors()
{
    // calculate the new Front vector
    glm::vec3 front;
    front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
    front.y = sin(glm::radians(Pitch));
    front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
    Front = glm::normalize(front);
    // also re-calculate the Right and Up vector
    Right = glm::normalize(glm::cross(Front, WorldUp));  // normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
    Up    = glm::normalize(glm::cross(Right, Front));
}

// processes input received from any keyboard-like input system. Accepts input parameter in the form of camera defined ENUM (to abstract it from windowing systems)
void Camera::ProcessKeyboard(Camera_Movement direction, float deltaTime)
{
    return;
}


// processes input received from a mouse scroll-wheel event. Only requires input on the vertical wheel-axis

// constructor with vectors
Dynamic_Camera::Dynamic_Camera(glm::vec3 position, glm::vec3 up, float yaw, float pitch)  : Camera::Camera(position, up, yaw, pitch)
{

}
// constructor with scalar values
Dynamic_Camera::Dynamic_Camera(float posX, float posY, float posZ, float upX, float upY, float upZ, float yaw, float pitch) : Camera::Camera(posX, posY, posZ, upX, upY, upZ, yaw, pitch)
{

}

// processes input received from any keyboard-like input system. Accepts input parameter in the form of camera defined ENUM (to abstract it from windowing systems)
void Dynamic_Camera::ProcessKeyboard(Camera_Movement direction, float deltaTime)
{
    float velocity = MovementSpeed * deltaTime;

    if (direction == FORWARD)
        Position += Front * velocity;
    if (direction == BACKWARD)
        Position -= Front * velocity;
    if (direction == LEFT)
        Position -= Right * velocity;
    if (direction == RIGHT)
        Position += Right * velocity;
    if (direction == UP)
        Position += Up * velocity;
    if (direction == DOWN)
        Position -= Up * velocity;
}

// processes input received from a mouse input system. Expects the offset value in both the x and y direction.
void Dynamic_Camera::ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch)
{
    xoffset *= MouseSensitivity;
    yoffset *= MouseSensitivity;

    Yaw   += xoffset;
    Pitch += yoffset;

    // make sure that when pitch is out of bounds, screen doesn't get flipped
    if (constrainPitch)
    {
        if (Pitch > 89.0f)
            Pitch = 89.0f;
        if (Pitch < -89.0f)
            Pitch = -89.0f;
    }

    // update Front, Right and Up Vectors using the updated Euler angles
    updateCameraVectors();
}



Orbit_Camera::Orbit_Camera(float radius, glm::vec3 orbit_point, glm::vec3 up, float yaw, float pitch) : Camera::Camera(glm::vec3(0.0,0.0,radius), up, yaw, pitch), orbit_radius(radius), theta(0.0), phi(90)
{
}


void Orbit_Camera::ProcessKeyboard(Camera_Movement direction, float deltaTime)
{
    float angleSpeed = 45*deltaTime;
    float velocity = MovementSpeed * deltaTime;
    if (direction == LEFT)
    {
        Yaw += angleSpeed;
        theta -= angleSpeed;
    }
    if (direction == RIGHT)
    {
        Yaw -= angleSpeed;
        theta += angleSpeed;
    }
    if (direction == FORWARD)
    {
        Pitch -= angleSpeed;  // Closer to pole
        phi -= angleSpeed;
    }
    if (direction == BACKWARD)
    {
        Pitch += angleSpeed;
        phi += angleSpeed;
    }

    if (direction == UP)
        orbit_radius -= velocity;
    if(direction == DOWN)
        orbit_radius += velocity;

    if (orbit_radius < 1.1)
        orbit_radius = 1.1;

    if (phi > 179.0f)
        phi = 179.0f;
    if (phi < 1.0)
        phi = 1.0;

    if (Pitch > 89.0f)
        Pitch = 89.0f;
    if (Pitch < -89.0f)
        Pitch = -89.0f;

    //update_position();
    Position = orbit_point + sphericalToCartesian(orbit_radius, phi, theta);
    updateCameraVectors();
}

void Orbit_Camera::update_position()
{
    Position = orbit_point + sphericalToCartesian(orbit_radius, phi, theta);
    Front = glm::normalize(orbit_point - Position);
    Right = glm::normalize(glm::cross(Front, glm::vec3(0.0f, 1.0f, 0.0f)));
    Up = glm::normalize(glm::cross(Right, Front));
}

void Orbit_Camera::ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch)
{
    return;
}

glm::vec3 sphericalToCartesian(float r, float phi, float theta)
{
    float x = r * sin(glm::radians(phi)) * sin(glm::radians(theta));
    float y = r * cos(glm::radians(phi));
    float z = r * sin(glm::radians(phi)) * cos(glm::radians(theta));
    return glm::vec3(x, y, z);
}
 


