#include "LIB/BitMath.h"
#include "LIB/STd.h"
#include "MCAL/DIO/DIO.h"
#include "MCAL/EEPROM/EEPROM.h"

#include "HAL/LCD/LCD.h"
#include "HAL/KP/KP.h"
#include <util/delay.h>

#include "HAL/KP/KP.h"






void main(void){
	u8 L_u8LCDStr[17] = {0};
	u8 L_u8LCDIterator = 0;
	u8 L_u8FirstPress = 1;
	HLCD_voidInit();
	HKP_voidInit(DIO_PORTC);
	if(MEEPROM_u8ReadData(0x00) != 255){  // noting written in the EEPROM
		HLCD_voidDisplayStr("Enter Password");
	} else HLCD_voidDisplayStr("Login");
	while(1){
		u8 L_u8TheButtonPressed = HKP_u8GetVakue(DIO_PORTC);
		if(L_u8TheButtonPressed == 255) continue;
		if(L_u8TheButtonPressed != '='){
			if(L_u8LCDIterator==0) HLCD_voidClrDisplay();
			L_u8LCDStr[L_u8LCDIterator] = L_u8TheButtonPressed;
			L_u8LCDIterator++;
			HLCd_voidSendData(L_u8TheButtonPressed);
		} else if(L_u8FirstPress){
			if(MEEPROM_u8ReadData(0x00) == 255){ // noting written in the EEPROM
				for(u8 i = 0; i< 16; i++)
					MEEPROM_voidWriteData(0x00 + i, L_u8LCDStr[i]);
				HLCD_voidClrDisplay();
				HLCD_voidDisplayStr("Confirm Password");
				L_u8FirstPress = 0;
				L_u8LCDIterator = 0;
				for (int i = 0; i < 16; i++) {
				    L_u8LCDStr[i] = 0;
				}
			} else{
				u8 L_u8IsEqual = 1;
					for(u8 i = 0; i < 16; i++){
						if(MEEPROM_u8ReadData(0x00+i) != L_u8LCDStr[i]){
							L_u8IsEqual = 0;
							break;
						}
					}
					HLCD_voidClrDisplay();
					if(L_u8IsEqual == 1){
						HLCD_voidDisplayStr("Right Password");
						L_u8LCDIterator = 0;
						for (int i = 0; i < 16; i++) {
							L_u8LCDStr[i] = 0;
						}

					} else{
						HLCD_voidDisplayStr("Wrong Password");
						L_u8LCDIterator = 0;
						for (int i = 0; i < 16; i++) {
							L_u8LCDStr[i] = 0;
						}
					}
			}

		} else{
				u8 L_u8IsEqual = 1;
				for(u8 i = 0; i < 16; i++){
					if(MEEPROM_u8ReadData(0x00+i) != L_u8LCDStr[i]){
						L_u8IsEqual = 0;
						break;
					}
				}
				HLCD_voidClrDisplay();
				if(L_u8IsEqual == 1){
					HLCD_voidDisplayStr("Password saved!");
					L_u8LCDIterator = 0;
					for (int i = 0; i < 16; i++) {
					    L_u8LCDStr[i] = 0;
					}

				} else{
					HLCD_voidDisplayStr("Try again");
					L_u8LCDIterator = 0;
					for (int i = 0; i < 16; i++) {
					    L_u8LCDStr[i] = 0;
					}
				}
		}
	}
}
