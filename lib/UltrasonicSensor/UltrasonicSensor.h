#pragma once 

class UltrasonicSensor {
    private:
        int triggerPin;
        int echoPin;
    public:
        UltrasonicSensor(int trigger, int echo);
        void begin();
        float getDistance();
};