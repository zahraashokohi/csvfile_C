#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include "csv.h"

#define PEAK_DONE_MARGIN        3    // /10 = 0.3 dBm margin

typedef struct
{
    int id;
    char name[50];
    float score;
    double salary;
} Employee;

typedef enum {
    LNB_OFF,
    LNB_13V,
    LNB_13V_TONE,
    LNB_18V,
    LNB_18V_TONE
} LNB_Voltage_t;

typedef enum{
	vertical, horizontal
}Polarization_t;
typedef enum {DVB = 0, Beacon }SignalModes;
typedef enum {CNR = 0, RSSI }ReportModes;

typedef enum{
	Tuner_OK = 0,
	Tuner_VoltageError,
	Tuner_ParameterSetError,
	Tuner_TimeoutError,
	Tuner_HardwareFault,
	Tuner_ParameterGetError
}Tuner_Errors;


typedef struct{
	float frequency;
	uint32_t local;
	uint32_t symbolRate; //or bandwidth in dvb mode
	SignalModes	signalMode;
	LNB_Voltage_t lnbVoltage;
	Polarization_t polarization;
}TunerParams_t;

typedef struct{

	int16_t power;
	uint8_t lock; // @suppress("Type cannot be resolved")
	ReportModes reportMode;
	float LNBVoltage; // is read from adc
	Tuner_Errors error; //represent Error number
}Tuner_t;

#define countPresets	30



typedef struct {
	uint8_t baudrate;
	uint8_t ipAddress;
	float lastAzimuth;
	float lastElevation;
	float lastPolar;
	uint32_t uuid;
	uint32_t flashCycle;
}SystemData_t;

typedef enum{
	M_DVB = 0,
	M_BEACON
}TunerMode;



typedef struct {
	char name[16];
	float 	satlliteLon;
	float 	tunerFrequency;
	uint32_t 	tunerSymbolRate;
	TunerMode 	tunerMode;
	Polarization_t 	polarization;
}SatConfigs;

typedef struct Node{
	SatConfigs config;
	uint8_t isAvailable;
	struct Node *nextNode;
	struct Node *prevNode;
}Node_t;
typedef struct {
	float satelliteLong;
	int magXOffset;
	int magYOffset;
	float magXScale;
	float magYScale;
	float magTiltScale;
	float declination;
	float tiltOffset;
	float azimuthOffset;
	float latDefault;
	float longDefault;
	uint8_t gpsOverWrite;

}MotionParams_t;

typedef struct {
	Node_t presets[countPresets];
	TunerParams_t TunerParams;
	MotionParams_t motionParams;
	//Other settings
	Node_t *selectedPreset;
	SystemData_t SystemParams;
	uint8_t systemPassword[4];
	uint32_t selectPresetIndex;
	float    peakDoneMargin;
	uint32_t CRC_V;
}SettingsData_t;

SettingsData_t settingsData = {0};

void settingsInit (void)
{

	settingsData.TunerParams.frequency = 11270;
	settingsData.TunerParams.polarization = vertical;
	settingsData.TunerParams.lnbVoltage = LNB_13V;
	settingsData.TunerParams.signalMode = DVB;
	settingsData.TunerParams.symbolRate = 27500;
	settingsData.TunerParams.local = 9750;

	settingsData.motionParams.satelliteLong = 26.0;
	settingsData.motionParams.tiltOffset = -19;
	settingsData.motionParams.magXOffset = 700;
	settingsData.motionParams.magYOffset = 900;
	settingsData.motionParams.azimuthOffset = 12.5;


	settingsData.motionParams.gpsOverWrite = 0;
	settingsData.motionParams.latDefault = 35.6892;
	settingsData.motionParams.longDefault = 51.3890;
	settingsData.motionParams.declination = 5.0f;

	settingsData.selectedPreset = NULL;

	settingsData.SystemParams.lastAzimuth = 134.234;
	settingsData.SystemParams.lastElevation = 35.345;
	settingsData.SystemParams.lastPolar = 13.56;

	settingsData.SystemParams.baudrate = 6;//115200 default
	 if(settingsData.SystemParams.flashCycle == 0xFFFFFFFF){
		 settingsData.SystemParams.flashCycle = 0;
	 }
	settingsData.systemPassword[0] = 0x31;
	settingsData.systemPassword[1] = 0x32;
	settingsData.systemPassword[2] = 0x33;
	settingsData.systemPassword[3] = 0x34;
	settingsData.SystemParams.ipAddress = 108;
	settingsData.peakDoneMargin = PEAK_DONE_MARGIN/10.00;

}
int main()
{
     const char *path = "setting.csv";
	 FieldDescriptor settingsFields[] =
	 {
	     {"frequency", TYPE_FLOAT, &settingsData.TunerParams.frequency},
	     {"local", TYPE_INT, &settingsData.TunerParams.local},
	     {"symbolRate", TYPE_INT, &settingsData.TunerParams.symbolRate},
	     {"signalMode", TYPE_INT, &settingsData.TunerParams.signalMode},
	     {"lnbVoltage", TYPE_INT, &settingsData.TunerParams.lnbVoltage},
	     {"polarization", TYPE_INT, &settingsData.TunerParams.polarization},
	     //motion
	     {"satelliteLong", TYPE_FLOAT, &settingsData.motionParams.satelliteLong},
	     {"magXOffset", TYPE_INT, &settingsData.motionParams.magXOffset},
	     {"magYOffset", TYPE_INT, &settingsData.motionParams.magYOffset},
	     {"magXScale", TYPE_FLOAT, &settingsData.motionParams.magXScale},
	     {"magYScale", TYPE_FLOAT, &settingsData.motionParams.magYScale},
	     {"magTiltScale", TYPE_FLOAT, &settingsData.motionParams.magTiltScale},
	     {"declination", TYPE_FLOAT, &settingsData.motionParams.declination},
	     {"tiltOffset", TYPE_FLOAT, &settingsData.motionParams.tiltOffset},
	     {"azimuthOffset", TYPE_FLOAT, &settingsData.motionParams.azimuthOffset},
	     {"latDefault", TYPE_FLOAT, &settingsData.motionParams.latDefault},
	     {"longDefault", TYPE_FLOAT, &settingsData.motionParams.longDefault},
	     {"gpsOverWrite", TYPE_UINT8, &settingsData.motionParams.gpsOverWrite},
	     //
	     {"selectedPreset", TYPE_INT, &settingsData.selectedPreset},
	     //SystemData_t
	     {"baudrate", TYPE_UINT8, &settingsData.SystemParams.baudrate},
	     {"ipAddress", TYPE_UINT8, &settingsData.SystemParams.ipAddress},
	     {"lastAzimuth", TYPE_FLOAT, &settingsData.SystemParams.lastAzimuth},
	     {"lastElevation", TYPE_FLOAT, &settingsData.SystemParams.lastElevation},
	     {"lastPolar", TYPE_FLOAT, &settingsData.SystemParams.lastPolar},
	     {"uuid", TYPE_INT, &settingsData.SystemParams.uuid},
	     {"flashCycle", TYPE_INT, &settingsData.SystemParams.flashCycle},
	     //
	     {"password", TYPE_STRING, settingsData.systemPassword},
	     //

	     {"selectPresetIndex", TYPE_INT, &settingsData.selectPresetIndex},
	     {"peakDoneMargin", TYPE_FLOAT, &settingsData.peakDoneMargin},
	     {"CRC_V", TYPE_INT, &settingsData.CRC_V},
	 };
	//load default presets
    settingsInit();
    if (writeCSVRow(path, settingsFields))
    {
        printf("CSV written successfully.\n");
    }
    else
    {
        printf("Error writing CSV.\n");
    }

        printf("frequency: %f\n", settingsData.TunerParams.frequency);
        printf("local: %d\n", settingsData.TunerParams.local);
        printf("symbolRate: %d\n", settingsData.TunerParams.symbolRate);
        printf("signalMode: %d\n", settingsData.TunerParams.signalMode);
        printf("lnbVoltage: %d\n", settingsData.TunerParams.lnbVoltage);
        printf("polarization: %d\n", settingsData.TunerParams.polarization);
        //motion
        printf("satelliteLong: %f\n", settingsData.motionParams.satelliteLong);
        printf("magXOffset: %d\n", settingsData.motionParams.magXOffset);
        printf("magYOffset: %d\n", settingsData.motionParams.magYOffset);
        printf("magXScale: %f\n", settingsData.motionParams.magXScale);
        printf("magYScale: %f\n", settingsData.motionParams.magYScale);
        printf("magTiltScale: %f\n", settingsData.motionParams.magTiltScale);
        printf("declination: %f\n", settingsData.motionParams.declination);
        printf("tiltOffset: %f\n", settingsData.motionParams.tiltOffset);
        printf("satelliteLong: %f\n", settingsData.motionParams.azimuthOffset);
        printf("latDefault: %f\n", settingsData.motionParams.latDefault);
        printf("longDefault: %f\n", settingsData.motionParams.longDefault);
        printf("gpsOverWrite: %d\n", settingsData.motionParams.gpsOverWrite);
        //
        printf("selectedPreset: %d\n", &settingsData.selectedPreset);
        //SystemParams
        printf("baudrate: %d\n", settingsData.SystemParams.baudrate);
        printf("ipAddress: %d\n", settingsData.SystemParams.ipAddress);
        printf("lastAzimuth: %f\n", settingsData.SystemParams.lastAzimuth);
        printf("lastElevation: %f\n", settingsData.SystemParams.lastElevation);
        printf("lastPolar: %f\n", settingsData.SystemParams.lastPolar);
        printf("uuid: %d\n", settingsData.SystemParams.uuid);
        printf("flashCycle: %d\n", settingsData.SystemParams.flashCycle);

        printf("password: %s\n", settingsData.systemPassword);

        printf("selectPresetIndex: %d\n", settingsData.selectPresetIndex);
        printf("peakDoneMargin: %f\n", settingsData.peakDoneMargin);
        printf("CRC_V: %d\n", settingsData.CRC_V);

    memset(&settingsData, 0,sizeof(settingsData));
    settingsData.SystemParams.ipAddress = 0;
    settingsData.SystemParams.baudrate = 0;
     printf("2 frequency: %f\n", settingsData.TunerParams.frequency);
    if (readCSVRow(path, settingsFields))
    {
        printf("\nRead from CSV:\n");
        printf("frequency: %f\n", settingsData.TunerParams.frequency);
        printf("local: %d\n", settingsData.TunerParams.local);
        printf("symbolRate: %d\n", settingsData.TunerParams.symbolRate);
        printf("signalMode: %d\n", settingsData.TunerParams.signalMode);
        printf("lnbVoltage: %d\n", settingsData.TunerParams.lnbVoltage);
        printf("polarization: %d\n", settingsData.TunerParams.polarization);
        //motion
        printf("satelliteLong: %f\n",settingsData.motionParams.satelliteLong);
        printf("magXOffset: %d\n", settingsData.motionParams.magXOffset);
        printf("magYOffset: %d\n", settingsData.motionParams.magYOffset);
        printf("magXScale: %f\n", settingsData.motionParams.magXScale);
        printf("magYScale: %f\n", settingsData.motionParams.magYScale);
        printf("magTiltScale: %f\n", settingsData.motionParams.magTiltScale);
        printf("declination: %f\n", settingsData.motionParams.declination);
        printf("tiltOffset: %f\n", settingsData.motionParams.tiltOffset);
        printf("satelliteLong: %f\n", settingsData.motionParams.azimuthOffset);
        printf("latDefault: %f\n", settingsData.motionParams.latDefault);
        printf("longDefault: %f\n", settingsData.motionParams.longDefault);
        printf("gpsOverWrite: %d\n", settingsData.motionParams.gpsOverWrite);
        //
        printf("selectedPreset: %d\n", &settingsData.selectedPreset);
        //SystemParams
        printf("baudrate: %d\n", settingsData.SystemParams.baudrate);
        printf("ipAddress: %d\n", settingsData.SystemParams.ipAddress);
        printf("lastAzimuth: %f\n", settingsData.SystemParams.lastAzimuth);
        printf("lastElevation: %f\n", settingsData.SystemParams.lastElevation);
        printf("lastPolar: %f\n", settingsData.SystemParams.lastPolar);
        printf("uuid: %d\n", settingsData.SystemParams.uuid);
        printf("flashCycle: %d\n", settingsData.SystemParams.flashCycle);

        printf("password: %s\n", settingsData.systemPassword);

        printf("selectPresetIndex: %d\n", settingsData.selectPresetIndex);
        printf("peakDoneMargin: %f\n", settingsData.peakDoneMargin);
        printf("CRC_V: %d\n", settingsData.CRC_V);


    }
    else
    {
        printf("Error reading CSV.\n");
    }

    return 0;
}
