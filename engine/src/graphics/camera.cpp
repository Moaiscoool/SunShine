#include <engine/graphics/camera.hpp>

void Camera::Init(float initX, float initY){
    x = initX;
    y = initY;
}

bool Camera::Update(){
    return true;
}

bool Camera::Shutdown(){
    return true;
}

void Camera::attach(){

}

void Camera::deattach(){
    
}