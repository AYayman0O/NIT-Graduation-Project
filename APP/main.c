#include "../LIB/BitMath.h"
#include "../LIB/STd.h"
#include "../MCAL/DIO/DIO.h"
#include "../MCAL/EEPROM/EEPROM.h"

#include "../HAL/LCD/LCD.h"
#include "../HAL/KP/KP.h"
#include <util/delay.h>






void main(void){
	u8 L_u8LCDStr[17] = {0};
	u8 L_u8LCDTem[17] = {0};
	u8 L_u8LCDIterator = 0;
	u8 L_u8State; // 0: Login state, 1: confirm state, 2: enter password state
 	HLCD_voidInit();
	HKP_voidInit(DIO_PORTC);

	if(MEEPROM_u8ReadData(0x00) != 255){  // noting written in the EEPROM
		HLCD_voidDisplayStr("Enter Password");
		L_u8State = 2;
	} else {
		HLCD_voidDisplayStr("Login");
		L_u8State = 0;
	}


	while(1){
		u8 L_u8TheButtonPressed = HKP_u8GetVakue(DIO_PORTC);
		if(L_u8TheButtonPressed == 255) continue;

		if(L_u8TheButtonPressed != '='){
			if(L_u8LCDIterator==0) HLCD_voidClrDisplay();
			L_u8LCDStr[L_u8LCDIterator] = L_u8TheButtonPressed;
			L_u8LCDIterator++;
			HLCd_voidSendData(L_u8TheButtonPressed);
		}
		else{ // "= pressed"

			// Login state
			if(L_u8State == 0){
				for(u8 i = 0; i < L_u8LCDIterator; i++){
					L_u8LCDTem[i] = L_u8LCDStr[i];
				}
				L_u8State = 1;
				HLCD_voidClrDisplay();
				HLCD_voidDisplayStr("Confirm Password");

			// confirm state
			} else if(L_u8State == 1){
				u8 L_u8IsEqual = 1;
					for(u8 i = 0; i < 16; i++){
						if(L_u8LCDTem[i] != L_u8LCDStr[i]){
							L_u8IsEqual = 0;
							break;
						}
					}
					HLCD_voidClrDisplay();
					if(L_u8IsEqual == 1){
						HLCD_voidDisplayStr("Password saved!");
						for(u8 i = 0; i< 16; i++){
							MEEPROM_voidWriteData(0x00 + i, L_u8LCDStr[i]);
						}
						L_u8State = 2;

					} else{
						HLCD_voidDisplayStr("Try again");
					}

			}
			// enter password state
			else{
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
				}
				 else{
					HLCD_voidDisplayStr("Wrong Password");
				}

			}

			//"Resetting the array"
			L_u8LCDIterator = 0;
		 	for (int i = 0; i < 16; i++) {
		 		L_u8LCDStr[i] = 0;

		 	 }
		}

	}
}
