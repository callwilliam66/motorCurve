#include <stdio.h>
#include <math.h>

typedef unsigned int uint32;
typedef float float32;
typedef int int32;  
#define PI 3.14159265358979323846f

typedef struct{
    int32  tacceleration;       // user input acceleration time in 
    int32  tdeceleration;       // user input deceleration time in ms
    int32  smaplefrequency;     // sampling frequency in Hz
    int32  maxvelocity;         // maximum velocity in pulse
    int32  initialvelocity;     // initial velocity in pulse
    int32  finalvelocity;       // final velocity in pulse 
}curveSettings;

typedef struct{

    uint32  targetposition;    // target position in pulse
    float32  acceleration;      // acceleration in pulse/s^2
    float32  deceleration;      // deceleration in pulse/s^2 
    int32    direction;         // movement direction
    int32   motioncomplete;     // motion complete flag
    int32   curvetype;          // curve type flag (0: trapezoidal, 1: delta-curve)
    int32   criticalposition;    // critical position for delta-curve in pulse
    
    uint32  expectpositioninpulse; // expected position in pulse

}StatusVars;

typedef struct{
    uint32 ultimecounter;        // ultimate counter for function profile
    float32 positionincrement;   // position increment per sample in pulse
    float32 velocityincrement;   // velocity increment per sample in pulse/s
    float32 accelerationincrement; // acceleration increment per sample in pulse/s^2
    float32 positionInfunction; // position in function profile in pulse
    float32 velocityInfunction; // velocity in function profile in pulse/s
    float32 accelerationInfunction; // acceleration in function profile in pulse/s^2
    int32  positioncompensat;   // position compensation in pulse  
}ControlRegs;

typedef struct {
    curveSettings  settings;
    StatusVars     status;
    ControlRegs    control;    
}TcurveRegs;

TcurveRegs curveRegs;

void InitializeCurvePlanner(TcurveRegs * cr, int32 sampleFrequency, int32 maxVelocity, int32 tAcceleration, int32 tDeceleration);
void PlanCurveMotion(TcurveRegs * cr, float32 targetPosition);
void UpdateCurveMotion(TcurveRegs * cr);
void CurveClear(TcurveRegs * cr);
int main() {
    
    return 0;
}

void InitializeCurvePlanner(TcurveRegs * cr, int32 sampleFrequency, int32 maxVelocity, int32 tAcceleration, int32 tDeceleration)
{
    cr->settings.smaplefrequency = sampleFrequency;         // sampling frequency in Hz
    cr->settings.maxvelocity = maxVelocity;             // maximum velocity in pulse/s
    cr->settings.tacceleration = tAcceleration;        // acceleration time in ms
    cr->settings.tdeceleration = tDeceleration;       // deceleration time in ms
    float32 tdaccel_sec = (float32)tAcceleration / 40000.0f;           // convert ms to seconds
    float32 tddecel_sec = (float32)tDeceleration / 40000.0f;       // convert ms to seconds
    cr->status.criticalposition = 0.5 * maxVelocity * (tdaccel_sec + tddecel_sec);             // critical position for delta-curve in pulse
}
void PlanCurveMotion(TcurveRegs * cr, float32 targetPosition)
{
    targetPosition > 0 ? (cr->status.direction = 1) : (cr->status.direction = -1);        // set movement direction
    cr->status.targetposition = targetPosition;               // set target position
    cr->status.motioncomplete = 0;                        // clear motion complete flag
    cr->status.acceleration = (float32)cr->settings.maxvelocity / ((float32)cr->settings.tacceleration / 40000.0f); // calculate acceleration in pulse/s^2
    cr->status.deceleration = (float32)cr->settings.maxvelocity / ((float32)cr->settings.tdeceleration / 40000.0f); // calculate deceleration in pulse/s^2
    targetPosition * cr->status.direction < cr->status.criticalposition ? (cr->status.curvetype = 1) : (cr->status.curvetype = 0); // determine curve type

}
void UpdateCurveMotion(TcurveRegs * cr)
{
    
}
void CurveClear(TcurveRegs * cr)
{

}