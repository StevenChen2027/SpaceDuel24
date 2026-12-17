/* Application configuration for the PIC24FJ64GA002. Keep the independent
 * joystick demo and its FRC-only configuration outside this target. */
#include <xc.h>
#pragma config FNOSC = FRCPLL, POSCMOD = NONE, IESO = OFF
#pragma config FCKSM = CSDCMD, GCP = OFF, GWRP = OFF
#pragma config FWDTEN = OFF, JTAGEN = OFF, ICS = PGx1
/* Audio and the existing display driver each lock PPS after their own pins. */
#pragma config IOL1WAY = OFF
