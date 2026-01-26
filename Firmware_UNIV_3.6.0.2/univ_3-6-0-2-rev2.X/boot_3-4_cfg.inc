    NOLIST
;==============================================================================
;
;    Filename:		    boot_config_3-4.inc
;    Date:		    March 2013
;
;    Author:		    Jacek Siwilo
;    Company:               hapcan.com 
;    Description:	    Bootloders's definitions for UNIV 3
;		
;==============================================================================


;==============================================================================
;===  BOOTLOADER REGISTERS in BANK 1  =========================================
;==============================================================================

BootRAM     EQU     0x01    ;bank number of RAM for bootloader
;==========================
;CAN RX buffer
bRXBCON     EQU     0100h
bRXBSIDH    EQU     0101h
bRXBSIDL    EQU     0102h
bRXBEIDH    EQU     0103h
bRXBEIDL    EQU     0104h
bRXBDLC     EQU     0105h
bRXBD0      EQU     0106h
bRXBD1      EQU     0107h
bRXBD2      EQU     0108h
bRXBD3      EQU     0109h
bRXBD4      EQU     010Ah
bRXBD5      EQU     010Bh
bRXBD6      EQU     010Ch
bRXBD7      EQU     010Dh
bRXBFULL    EQU     010Eh   ;CAN buffer ful flag
bFIRMFLAG   EQU     010Fh   ;firmware started completely flag
;==========================
;uart RX buffer
bRB0        EQU     0110h
bRB1        EQU     0111h
bRB2        EQU     0112h
bRB3        EQU     0113h
bRB4        EQU     0114h
bRB5        EQU     0115h
bRB6        EQU     0116h
bRB7        EQU     0117h
bRB8        EQU     0118h
bRB9        EQU     0119h
bRB10       EQU     011Ah
bRB11       EQU     011Bh
bRB12       EQU     011Ch
bRB13       EQU     011Dh
bRB14       EQU     011Eh
bRB15       EQU     011Fh
bRB16       EQU     0120h
bRB17       EQU     0121h
bRB18       EQU     0122h
bRB19       EQU     0123h
bRB20       EQU     0124h
bRB21       EQU     0125h
bRB22       EQU     0126h
bRB23       EQU     0127h
bRB24       EQU     0128h
bRB25       EQU     0129h
bRB26       EQU     012Ah
bRB27       EQU     012Bh
bRB28       EQU     012Ch
bRB29       EQU     012Dh
bRBOVF      EQU     012Eh
bRBCNT      EQU     012Fh
;==========================
;CAN TX buffer
bTXBCON     EQU     0130h
bTXBSIDH    EQU     0131h
bTXBSIDL    EQU     0132h
bTXBEIDH    EQU     0133h
bTXBEIDL    EQU     0134h
bTXBDLC     EQU     0135h
bTXBD0      EQU     0136h
bTXBD1      EQU     0137h
bTXBD2      EQU     0138h
bTXBD3      EQU     0139h
bTXBD4      EQU     013Ah
bTXBD5      EQU     013Bh
bTXBD6      EQU     013Ch
bTXBD7      EQU     013Dh
;==========================
;uart TX buffer
bTB0        EQU     0140h
bTB1        EQU     0141h
bTB2        EQU     0142h
bTB3        EQU     0143h
bTB4        EQU     0144h
bTB5        EQU     0145h
bTB6        EQU     0146h
bTB7        EQU     0147h
bTB8        EQU     0148h
bTB9        EQU     0149h
bTB10       EQU     014Ah
bTB11       EQU     014Bh
bTB12       EQU     014Ch
bTB13       EQU     014Dh
bTB14       EQU     014Eh
bTB15       EQU     014Fh
;==========================
;general use bootloader registers
bR0         EQU     0150h   ;NORMAL check firmware
bR1         EQU     0151h   ;NORMAL UART receive msg;
bR2         EQU     0152h   ;NORMAL UART receive msg; UART receive msg recog; 
bR3         EQU     0153h   ;NORMAL UART transmit
bR4         EQU     0154h   ;NORMAL check if pll; PROGR check if pll
bR5         EQU     0155h   ;NORMAL check if pll; PROGR check if pll
bR6         EQU     0156h   ;NORMAL boot indicat; PROGR boot indicat
bR7         EQU     0157h   ;NORMAL boot indicat; PROGR boot indicat
bR8         EQU     0158h   ;NORMAL boot indicat; PROGR boot indicat
bR9         EQU     0159h   ;                   
bR10	    EQU     015Ah   ;                     PROGR CAN program eeprom
bR11	    EQU     015Bh   ;                     PROGR UART program eeprom
bR12	    EQU     015Ch   ;                     PROGR UART transmit
bR13	    EQU     015Dh   ;                     PROGR UART receive msg
bR14	    EQU     015Eh   ;                     PROGR UART receive msg reco
bR15	    EQU     015Fh   ;                     PROGR UART receive msg reco
;==========================
;bFLAGS1 bits
FirmError       EQU 0000h   ;firmware error
FirmWrongChsm   EQU 0002h   ;firmware wrong checksum
FirmWrongType   EQU 0003h   ;firmware wrong type
;other bootloader registers
bFLAGS1     EQU     0160h		
bChSum2     EQU     0161h   ;counted checksum by bootloader
bChSum1     EQU     0162h
bChSum0     EQU     0163h
bFSum2      EQU     0164h   ;checksum written in firmware
bFSum1      EQU     0165h
bFSum0      EQU     0166h
bFTyp3      EQU     0167h   ;firmware type written in firmware
bFTyp2      EQU     0168h
bFTyp1      EQU     0169h
bFTyp0      EQU     016Ah
bType3      EQU     016Bh   ;firmware type written in ID
bType2      EQU     016Ch
bType1      EQU     016Dh
bType0      EQU     016Eh
bUART       EQU     016Fh   ;uart enabled flag
;==========================
;bootloader shadow registers for high interrupt
bSTATUS_H   EQU     0170h
bWREG_H     EQU     0171h
bBSR_H      EQU     0172h
bPIR1_H     EQU     0173h
bPIR4_H     EQU     0174h
bPIR5_H     EQU     0175h
bCANSTAT_H  EQU     0176h
bCANCON_H   EQU     0177h
bFSR0L_H    EQU     0178h
bFSR0H_H    EQU     0179h
bFSR1L_H    EQU     017Ah
bFSR1H_H    EQU     017Bh
bTABLAT_H   EQU     017Ch
bTBLPTRL_H  EQU     017Dh
bTBLPTRH_H  EQU     017Eh
bTBLPTRU_H  EQU     017Fh
bINTCON_H   EQU     0180h
bEECON1_H   EQU     0181h
bEEDATA_H   EQU     0182h
bEEADRH_H   EQU     0183h
bEEADR_H    EQU     0184h
bTRISA_H    EQU     0185h
bADCON2_H   EQU     0186h
bADCON1_H   EQU     0187h
bADCON0_H   EQU     0188h
bANCON0_H   EQU     0189h
bADRESL_H   EQU     018Ah
bADRESH_H   EQU     018Bh
bRCSTA1_H   EQU     018Ch
bTXSTA1_H   EQU     018Dh
bPMD1_H     EQU     018Eh
bCOMSTAT_H  EQU     018Fh
;==========================
;bootloader shadow registers for low interrupt
bSTATUS_L   EQU     0190h
bWREG_L     EQU     0191h
bBSR_L      EQU     0192h
bPIR1_L     EQU     0193h
bPIR4_L     EQU     0194h
bPIR5_L     EQU     0195h
bCANSTAT_L  EQU     0196h
bCANCON_L   EQU     0197h
bFSR0L_L    EQU     0198h
bFSR0H_L    EQU     0199h
bFSR1L_L    EQU     019Ah
bFSR1H_L    EQU     019Bh
bTABLAT_L   EQU     019Ch
bTBLPTRL_L  EQU     019Dh
bTBLPTRH_L  EQU     019Eh
bTBLPTRU_L  EQU     019Fh
bINTCON_L   EQU     01A0h
bEECON1_L   EQU     01A1h
bEEDATA_L   EQU     01A2h
bEEADRH_L   EQU     01A3h
bEEADR_L    EQU     01A4h
bTRISA_L    EQU     01A5h
bADCON2_L   EQU     01A6h
bADCON1_L   EQU     01A7h
bADCON0_L   EQU     01A8h
bANCON0_L   EQU     01A9h
bADRESL_L   EQU     01AAh
bADRESH_L   EQU     01ABh
bRCSTA1_L   EQU     01ACh
bTXSTA1_L   EQU     01ADh
bPMD1_L     EQU     01AEh
bCOMSTAT_L  EQU     01AFh

;==============================================================================
    LIST
