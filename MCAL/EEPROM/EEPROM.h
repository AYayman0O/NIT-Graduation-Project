/*
 * EEPROM.h
 *
 *  Created on: Aug 10, 2026
 *      Author: Mohammed Ramadan
 */

#ifndef MCAL_EEPROM_EEPROM_H_
#define MCAL_EEPROM_EEPROM_H_

#define EEAR    (*(volatile u16*)(0x3E))
#define EEDR    (*(volatile u8* )(0x3D))
#define EECR    (*(volatile u8* )(0x3C))

void MEEPROM_voidWriteData (u16 A_u8Address , u8 A_u8Data) ;
u8   MEEPROM_u8ReadData    (u16 A_u8Address) ;
#endif /* MCAL_EEPROM_EEPROM_H_ */
