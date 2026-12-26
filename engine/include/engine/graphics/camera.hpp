#pragma once

class Camera {
    private:
    public:
        float x;
        float y;
        float zoom;

        void attach();
        void deattach();

        void Init(float initX, float initY);
        bool Update();
        bool Shutdown();
};