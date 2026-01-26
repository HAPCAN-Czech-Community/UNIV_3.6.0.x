    NOLIST
;==============================================================================
;   MIT License
;
;   Copyright (c) 2026 HAPCAN Home Automation Project (http://hapcan.com)
;
;   Permission is hereby granted, free of charge, to any person obtaining a copy
;   of this software and associated documentation files (the "Software"), to deal
;   in the Software without restriction, including without limitation the rights
;   to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
;   copies of the Software, and to permit persons to whom the Software is
;   furnished to do so, subject to the following conditions:
;
;   The above copyright notice and this permission notice shall be included in all
;   copies or substantial portions of the Software.
;
;   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
;   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
;   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
;   AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
;   LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
;   OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
;   SOFTWARE.
;==============================================================================

;==============================================================================
;                         DEFAULT CONFIG DATA
;==============================================================================
PSECT eedata, class=EEDATA                                         ;linker data
    ORG     0x08
    DB      0x00,0x00,0x00,0x00,0x00,0xFF,0xFF,0x04,0x00,0x02
;            |    |         |         |         |         |____ linear curve
;            |    |         |         |         |______________ dimming speed (5s)
;            |    |         |         |________________________ power up dimmer fixed maximum value (255)
;            |    |         |__________________________________ power up dimmer fixed minimum value (0)
;            |    |____________________________________________ power up dimmer fixed state value (0)
;            |_________________________________________________ no memory, on power up takes values from fixed registers

;FLASH       code    0x008600                                    ;user defined dimmer characteristic
CHAR_USER   EQU     0x008600        
;    DW      0x0810,0x1820,0x2830,0x3840,0x4850,0x5860,0x6870,0x7880
;    DW      0x8890,0x98A0,0xA8B0,0xB8C0,0xC8D0,0xD8E0,0xE8F0,0xF8FF

;==============================================================================
;                         FIRMWARE REGISTER DEFINITIONS
;==============================================================================
;definitions
CHANNELSNR          SET 1           ;number of channels

;eeprom config
E_PHASE1_SOURCE     SET CONFIG0     ;defines settings on power up
E_MEM_BIT            SET 0          ;bit<0> - PHASE1_MEM state memory;    values: '1' - when module turn on it goes to last remembered state, '0' - no memory of last state
E_VAL_BIT            SET 1          ;bit<1> - PHASE1_VAL power up source; values: '1' - value from last saved, '0' - from fixed power up value
E_MIN_BIT            SET 2          ;bit<2> - PHASE1_MIN dimmer minimum;  values: '1' - value from last saved, '0' - from fixed power up value
E_MAX_BIT            SET 3          ;bit<3> - PHASE1_MAX dimmer maximum;  values: '1' - value from last saved, '0' - from fixed power up value
E_SPEED_BIT          SET 4          ;bit<4> - PHASE1_SPEED dimmer speed;  values: '1' - value from last saved, '0' - from fixed power up value
E_PHASE1_VAL_FIXED  SET CONFIG1     ;power up fixed value
E_PHASE1_VAL_SAVED  SET CONFIG2     ;last saved dimmer value in eeprom state
E_PHASE1_MIN_FIXED  SET CONFIG3     ;power up fixed minimum value
E_PHASE1_MIN_SAVED  SET CONFIG4     ;last saved minimum in eeprom value
E_PHASE1_MAX_FIXED  SET CONFIG5     ;power up fixed maximum value
E_PHASE1_MAX_SAVED  SET CONFIG6     ;last saved maximum in eeprom value
E_PHASE1_SPEED_FIXED SET CONFIG7    ;power up fixed dimming speed (dimmer running time from value 0% to 100%), value 0-255 (1s-256s)
E_PHASE1_SPEED_SAVED SET CONFIG8    ;last saved dimming speed
E_PHASE1_CURVE      SET CONFIG9     ;dimmer characteristic curve (00-default, 01-user defined, 02-linear, 03-square, 04-incadescent, 05-LED)

;external signals
MOSFET_PORT         SET PORTC       ;transistor gate pin
MOSFET_PIN           SET 2
OVRH_PORT           SET PORTB       ;overheating signaling pin
OVRH_PIN             SET 0

;dimmer registers
R0                  EQU 0000h	    ;general registers
R1                  EQU 0001h
PHASE_FLAG          EQU 0002h	    ;FLAG register
Ch1LastWasBright     EQU 0          ;last was brigtening if '1' or dimming if '0'
Ch1ChangeSlow        EQU 4          ;change phase slowly if '1' or immediately if '0'
DIMMER_ERROR        EQU 0003h	    ;holds dimmer errors
NoMainsErr           EQU 0          ;no mains
OvrhErr              EQU 1          ;overheating
DIMMER_ERROR_COPY   EQU 0004h	    ;copy of last sent state of ERROR
MAINS_TIMER         EQU 0005h	    ;time after which no power is indicated (in seconds)
LoopCnt             EQU 0006h	    ;loop counter in local procedures

PERIOD_H            EQU 0010h	    ;mains period - reg H (in us)
PERIOD_L            EQU 0011h	    ;mains period - reg L
PHASE_ON_H          EQU 0012h	    ;time in us when MOSFET is ON - value H
PHASE_ON_L          EQU 0013h	    ;time in us when MOSFET is ON - value L
;PHASE_ON_H_COPY     EQU 0014h	     ;saved value H
;PHASE_ON_L_COPY     EQU 0015h	     ;saved value L


PHASE1_MIN          EQU 0016h	    ;dimer minimum
PHASE1_MAX          EQU 0017h	    ;dimmer maximum
PHASE1              EQU 0018h	    ;dimmer desired value
PHASE1_WORK         EQU 0019h	    ;dimmer working phase value
PHASE1_COPY         EQU 001Ah	    ;copy of last sent state of PHASE
PHASE1_STARTCNT     EQU 001Bh	    ;START instr counter
PHASE1_SPEED        EQU 001Ch	    ;running time between 0 and 255 of dimmer values
PHASE1_MEM          EQU 001Dh	    ;memory value register

PHASE1_CNT_U        EQU 0020h	    ;PHASE1 step counter (for smooth dimming)
PHASE1_CNT_H        EQU 0021h
PHASE1_CNT_L        EQU 0022h
PHASE_STEP_U        EQU 0023h	    ;calculated PHASE step that must be added on each 20ms
PHASE_STEP_H        EQU 0024h
PHASE_STEP_L        EQU 0025h

DIVIDEND_U          EQU 0034h	    ;working regs for DecPhaseGet20msStep
DIVIDEND_H          EQU 0035h
DIVIDEND_L          EQU 0036h
DIVISOR_H           EQU 0037h
DIVISOR_L           EQU 0038h
REMAINDER_H         EQU 0039h
REMAINDER_L         EQU 003Ah
BIT_COUNTER         EQU 003Bh
       

;==============================================================================
;                         ROUTINES REGISTERS
;==============================================================================

;------------------------------
;   WORKING INSTRUCTION REGS
;------------------------------
INSTR1      EQU     0050h
INSTR2      EQU     0051h
INSTR3      EQU     0052h
INSTR4      EQU     0053h
INSTR5      EQU     0054h
INSTR6      EQU     0055h
INSTR7      EQU     0056h
INSTR8      EQU     0057h
TIMER       EQU     0058h
SUBTIMER1   EQU     0059h
SUBTIMER2   EQU     005Ah

;------------------------------
;   INTERRUPT SHADOW REGS
;------------------------------
STATUS_HIGH EQU     0060h
WREG_HIGH   EQU     0061h
BSR_HIGH    EQU     0062h
FSR0L_HIGH  EQU     0063h
FSR0H_HIGH  EQU     0064h
FSR1L_HIGH  EQU     0065h
FSR1H_HIGH  EQU     0066h
STATUS_LOW  EQU     0067h
WREG_LOW    EQU     0068h
BSR_LOW     EQU     0069h
FSR0L_LOW   EQU     006Ah
FSR0H_LOW   EQU     006Bh
FSR1L_LOW   EQU     006Ch
FSR1H_LOW   EQU     006Dh
INTCON_SHD  EQU     006Eh

;------------------------------
;   FIFO REGISTERS
;------------------------------
RXFIFOSIZE  EQU     42              ;size of CAN RX FIFO buffer
TXFIFOSIZE  EQU     42              ;size of CAN TX FIFO buffer
RXFIFORAM   EQU     0x300           ;begining of RX FIFO in RAM
TXFIFORAM   EQU     0x500           ;begining of TX FIFO in RAM
;CAN RX FIFO input buffer
RXFIFOIN0   EQU     0070h
RXFIFOIN1   EQU     0071h
RXFIFOIN2   EQU     0072h
RXFIFOIN3   EQU     0073h
RXFIFOIN4   EQU     0074h
RXFIFOIN5   EQU     0075h
RXFIFOIN6   EQU     0076h
RXFIFOIN7   EQU     0077h
RXFIFOIN8   EQU     0078h
RXFIFOIN9   EQU     0079h
RXFIFOIN10  EQU     007Ah
RXFIFOIN11  EQU     007Bh
;CAN RX FIFO output buffer
RXFIFO0     EQU     007Ch     
RXFIFO1     EQU     007Dh
RXFIFO2     EQU     007Eh
RXFIFO3     EQU     007Fh
RXFIFO4     EQU     0080h
RXFIFO5     EQU     0081h
RXFIFO6     EQU     0082h
RXFIFO7     EQU     0083h
RXFIFO8     EQU     0084h
RXFIFO9     EQU     0085h
RXFIFO10    EQU     0086h
RXFIFO11    EQU     0087h
;CAN TX FIFO input buffer
TXFIFOIN0   EQU     0088h     
TXFIFOIN1   EQU     0089h
TXFIFOIN2   EQU     008Ah
TXFIFOIN3   EQU     008Bh
TXFIFOIN4   EQU     008Ch
TXFIFOIN5   EQU     008Dh
TXFIFOIN6   EQU     008Eh
TXFIFOIN7   EQU     008Fh
TXFIFOIN8   EQU     0090h
TXFIFOIN9   EQU     0091h
TXFIFOIN10  EQU     0092h
TXFIFOIN11  EQU     0093h
;CAN TX FIFO output buffer
TXFIFO0     EQU     0094h
TXFIFO1     EQU     0095h
TXFIFO2     EQU     0096h
TXFIFO3     EQU     0097h
TXFIFO4     EQU     0098h
TXFIFO5     EQU     0099h
TXFIFO6     EQU     009Ah
TXFIFO7     EQU     009Bh
TXFIFO8     EQU     009Ch
TXFIFO9     EQU     009Dh
TXFIFO10    EQU     009Eh
TXFIFO11    EQU     009Fh
;CAN FIFO RX registers
RXTOP       EQU     00A0h     ;FIFO RX stack top
RXCNT       EQU     00A1h     ;FIFO RX current stack depth
RXCNTMX     EQU     00A2h     ;FIFO RX maximum reached stack depth
RXFIFOR0    EQU     00A3h     ;working register
RXFIFOR1    EQU     00A4h     ;working register
;CAN FIFO TX registers
TXTOP       EQU     00A5h     ;FIFO RX stack top
TXCNT       EQU     00A6h     ;FIFO RX current stack depth
TXCNTMX     EQU     00A7h     ;FIFO RX maximum reached stack depth
TXFIFOR0    EQU     00A8h     ;working register
TXFIFOR1    EQU     00A9h     ;working register

;------------------------------
;   HEALTH CHECK REGISTERS
;------------------------------
CANINTCNT   EQU     00AAh     ;counts can reinitialization events
TRSMTTIMER  EQU     00ABh     ;counts seconds when transmit buffers are busy

;------------------------------
;   UPTIME REGISTERS
;------------------------------
UPTIME0     EQU     00ACh
UPTIME1     EQU     00ADh
UPTIME2     EQU     00AEh
UPTIME3     EQU     00AFh

;------------------------------
;   WORKING REGISTERS
;------------------------------
ROUT0       EQU     00B0h     ;CanTransmit routine
ROUT1       EQU     00B1h     ;ProcessSystemMessage routine (HealthAskClear)
ROUT2       EQU     00B2h     ;CheckAgainstBoxes routine
ROUT3       EQU     00B3h     ;CheckAgainstBoxes routine
ROUT4       EQU     00B4h     ;ProcessSystemMessage routine (ChannelName)
ROUT5       EQU     00B5h     ;ProcessSystemMessage routine (ChannelName)       
;Flag register
TIMER0_1000ms EQU   00BDh     ;Timer 0 interrupt occurred flag
TIMER2_20ms EQU     00BEh     ;Timer 2 interrupt occurred flag
EEPROMTIMER EQU     00BFh     ;Save node states to EEPROM timer (6s)


;------------------------------
;   BOX REGISTERS
;------------------------------
BOXADR      EQU     00C0h
BOXEN       EQU     00C1h
SAVEENBITS  EQU     00C2h     ;Box enable bits need to be saved into EEPROM flag

BOXMASK1    EQU     00D0h     ;enable/disable/toggle box mask
BOXMASK2    EQU     00D1h
BOXMASK3    EQU     00D2h
BOXMASK4    EQU     00D3h
BOXMASK5    EQU     00D4h
BOXMASK6    EQU     00D5h
BOXMASK7    EQU     00D6h
BOXMASK8    EQU     00D7h
BOXMASK9    EQU     00D8h
BOXMASK10   EQU     00D9h
BOXMASK11   EQU     00DAh
BOXMASK12   EQU     00DBh
BOXMASK13   EQU     00DCh
BOXMASK14   EQU     00DDh
BOXMASK15   EQU     00DEh
BOXMASK16   EQU     00DFh

BOXFIL1     EQU     00E0h     ;message filter
BOXFIL2     EQU     00E1h
BOXFIL3     EQU     00E2h
BOXFIL4     EQU     00E3h
BOXFIL5     EQU     00E4h
BOXFIL6     EQU     00E5h
BOXFIL7     EQU     00E6h
BOXFIL8     EQU     00E7h
BOXFIL9     EQU     00E8h
BOXFIL10    EQU     00E9h
BOXFIL11    EQU     00EAh
BOXFIL12    EQU     00EBh
BOXFIL1C    EQU     00ECh     ;message filter condition
BOXFIL2C    EQU     00EDh
BOXFIL3C    EQU     00EEh
BOXFIL4C    EQU     00EFh
BOXFIL5C    EQU     00F0h
BOXFIL6C    EQU     00F1h
BOXFIL7C    EQU     00F2h
BOXFIL8C    EQU     00F3h
BOXFIL9C    EQU     00F4h
BOXFIL10C   EQU     00F5h
BOXFIL11C   EQU     00F6h
BOXFIL12C   EQU     00F7h
BOXINSTR1   EQU     00F8h     ;instruction in box
BOXINSTR2   EQU     00F9h
BOXINSTR3   EQU     00FAh
BOXINSTR4   EQU     00FBh
BOXINSTR5   EQU     00FCh
BOXINSTR6   EQU     00FDh
BOXINSTR7   EQU     00FEh
BOXINSTR8   EQU     00FFh

;------------------------------
;   CHANNEL REGISTERS
;------------------------------
Instr1Ch1   EQU     0700h
Instr2Ch1   EQU     0701h
Instr3Ch1   EQU     0702h
Instr4Ch1   EQU     0703h
Instr5Ch1   EQU     0704h
Instr6Ch1   EQU     0705h
Instr7Ch1   EQU     0706h
Instr8Ch1   EQU     0707h
TimerCh1    EQU     0708h
SubTmr1Ch1  EQU     0709h
SubTmr2Ch1  EQU     070Ah
Instr1Ch2   EQU     070Bh
Instr2Ch2   EQU     070Ch
Instr3Ch2   EQU     070Dh
Instr4Ch2   EQU     070Eh
Instr5Ch2   EQU     070Fh
Instr6Ch2   EQU     0710h
Instr7Ch2   EQU     0711h
Instr8Ch2   EQU     0712h
TimerCh2    EQU     0713h
SubTmr1Ch2  EQU     0714h
SubTmr2Ch2  EQU     0715h
Instr1Ch3   EQU     0716h
Instr2Ch3   EQU     0717h
Instr3Ch3   EQU     0718h
Instr4Ch3   EQU     0719h
Instr5Ch3   EQU     071Ah
Instr6Ch3   EQU     071Bh
Instr7Ch3   EQU     071Ch
Instr8Ch3   EQU     071Dh
TimerCh3    EQU     071Eh
SubTmr1Ch3  EQU     071Fh
SubTmr2Ch3  EQU     0720h
Instr1Ch4   EQU     0721h
Instr2Ch4   EQU     0722h
Instr3Ch4   EQU     0723h
Instr4Ch4   EQU     0724h
Instr5Ch4   EQU     0725h
Instr6Ch4   EQU     0726h
Instr7Ch4   EQU     0727h
Instr8Ch4   EQU     0728h
TimerCh4    EQU     0729h
SubTmr1Ch4  EQU     072Ah
SubTmr2Ch4  EQU     072Bh
Instr1Ch5   EQU     072Ch
Instr2Ch5   EQU     072Dh
Instr3Ch5   EQU     072Eh
Instr4Ch5   EQU     072Fh
Instr5Ch5   EQU     0730h
Instr6Ch5   EQU     0731h
Instr7Ch5   EQU     0732h
Instr8Ch5   EQU     0733h
TimerCh5    EQU     0734h
SubTmr1Ch5  EQU     0735h
SubTmr2Ch5  EQU     0736h
Instr1Ch6   EQU     0737h
Instr2Ch6   EQU     0738h
Instr3Ch6   EQU     0739h
Instr4Ch6   EQU     073Ah
Instr5Ch6   EQU     073Bh
Instr6Ch6   EQU     073Ch
Instr7Ch6   EQU     073Dh
Instr8Ch6   EQU     073Eh
TimerCh6    EQU     073Fh
SubTmr1Ch6  EQU     0740h
SubTmr2Ch6  EQU     0741h
Instr1Ch7   EQU     0742h
Instr2Ch7   EQU     0743h
Instr3Ch7   EQU     0744h
Instr4Ch7   EQU     0745h
Instr5Ch7   EQU     0746h
Instr6Ch7   EQU     0747h
Instr7Ch7   EQU     0748h
Instr8Ch7   EQU     0749h
TimerCh7    EQU     074Ah
SubTmr1Ch7  EQU     074Bh
SubTmr2Ch7  EQU     074Ch
Instr1Ch8   EQU     074Dh
Instr2Ch8   EQU     074Eh
Instr3Ch8   EQU     074Fh
Instr4Ch8   EQU     0750h
Instr5Ch8   EQU     0751h
Instr6Ch8   EQU     0752h
Instr7Ch8   EQU     0753h
Instr8Ch8   EQU     0754h
TimerCh8    EQU     0755h
SubTmr1Ch8  EQU     0756h
SubTmr2Ch8  EQU     0757h
Instr1Ch9   EQU     0758h
Instr2Ch9   EQU     0759h
Instr3Ch9   EQU     075Ah
Instr4Ch9   EQU     075Bh
Instr5Ch9   EQU     075Ch
Instr6Ch9   EQU     075Dh
Instr7Ch9   EQU     075Eh
Instr8Ch9   EQU     075Fh
TimerCh9    EQU     0760h
SubTmr1Ch9  EQU     0761h
SubTmr2Ch9  EQU     0762h
Instr1Ch10  EQU     0763h
Instr2Ch10  EQU     0764h
Instr3Ch10  EQU     0765h
Instr4Ch10  EQU     0766h
Instr5Ch10  EQU     0767h
Instr6Ch10  EQU     0768h
Instr7Ch10  EQU     0769h
Instr8Ch10  EQU     076Ah
TimerCh10   EQU     076Bh
SubTmr1Ch10 EQU     076Ch
SubTmr2Ch10 EQU     076Dh

;==============================================================================
;                             COPPIED EEPROM
;==============================================================================
;eeprom last used address
EEPROM_U    EQU     0202h
EEPROM_H    EQU     0203h
EEPROM_L    EQU     0204h
;flash last used address
FLASH_U     EQU     0205h
FLASH_H     EQU     0206h
FLASH_L     EQU     0207h
;eeprom module config
CONFIG0     EQU     0208h
CONFIG1     EQU     0209h
CONFIG2     EQU     020Ah
CONFIG3     EQU     020Bh
CONFIG4     EQU     020Ch
CONFIG5     EQU     020Dh
CONFIG6     EQU     020Eh
CONFIG7     EQU     020Fh
CONFIG8     EQU     0210h
CONFIG9     EQU     0211h
CONFIG10    EQU     0212h
CONFIG11    EQU     0213h
CONFIG12    EQU     0214h
CONFIG13    EQU     0215h
CONFIG14    EQU     0216h
CONFIG15    EQU     0217h
CONFIG16    EQU     0218h
CONFIG17    EQU     0219h
CONFIG18    EQU     021Ah
CONFIG19    EQU     021Bh
CONFIG20    EQU     021Ch
CONFIG21    EQU     021Dh
CONFIG22    EQU     021Eh
CONFIG23    EQU     021Fh
;module id
NODENR      EQU     0226h     ;node number
GROUPNR     EQU     0227h     ;node group number
;health check regs
;res        EQU     0228h
;res        EQU     0229h
;res        EQU     022Ah
RXCNTMXEE   EQU     022Bh     ;maximum achieved CAN RX FIFO depth
TXCNTMXEE   EQU     022Ch     ;maximum achieved CAN TX FIFO depth
CANINTCNTEE EQU     022Dh     ;can engine reinitialization number
RXERRCNTEE  EQU     022Eh     ;CAN receive errors
TXERRCNTEE  EQU     022Fh     ;CAN transmit errors
;enable box registers
ENBOX08     EQU     0240h     ;boxes 1-8
ENBOX16     EQU     0241h
ENBOX24     EQU     0242h
ENBOX32     EQU     0243h
ENBOX40     EQU     0244h
ENBOX48     EQU     0245h
ENBOX56     EQU     0246h
ENBOX64     EQU     0247h
ENBOX72     EQU     0248h
ENBOX80     EQU     0249h
ENBOX88     EQU     024Ah
ENBOX96     EQU     024Bh
ENBOX104    EQU     024Ch
ENBOX112    EQU     024Dh
ENBOX120    EQU     024Eh
ENBOX128    EQU     024Fh     ;boxes 121-128


;==============================================================================
;                   BOOTLOADER REGISTERS - DO NOT CHANGE
;==============================================================================
;CAN receive buffer
RxBCON      EQU     0100h
CANFRAME1   EQU     0101h
CANFRAME2   EQU     0102h
CANNODE     EQU     0103h
CANGROUP    EQU     0104h
CANDLC      EQU     0105h
CAND0       EQU     0106h
CAND1       EQU     0107h
CAND2       EQU     0108h
CAND3       EQU     0109h
CAND4       EQU     010Ah
CAND5       EQU     010Bh
CAND6       EQU     010Ch
CAND7       EQU     010Dh
CANFULL     EQU     010Eh     ;CAN buffer full flag
FIRMREADY   EQU     010Fh     ;firmware started completely flag
;------------------------------
;UART receive buffer
UART0       EQU     0110h
UART1       EQU     0111h
UART2       EQU     0112h
UART3       EQU     0113h
UART4       EQU     0114h
UART5       EQU     0115h
UART6       EQU     0116h
UART7       EQU     0117h
UART8       EQU     0118h
UART9       EQU     0119h
UART10      EQU     011Ah
UART11      EQU     011Bh
UART12      EQU     011Ch
UART13      EQU     011Dh
UART14      EQU     011Eh
UART15      EQU     011Fh
UART16      EQU     0120h
UART17      EQU     0121h
UART18      EQU     0122h
UART19      EQU     0123h
UART20      EQU     0124h
UART21      EQU     0125h
UART22      EQU     0126h
UART23      EQU     0127h
UART24      EQU     0128h
UART25      EQU     0129h
UART26      EQU     012Ah
UART27      EQU     012Bh
UART28      EQU     012Ch
UART29      EQU     012Dh
UARTOVF     EQU     012Eh     ;overflow indicator
UARTCNT     EQU     012Fh     ;uart buffer counter
;------------------------------
;bootloader other regs
UARTON      EQU     016Fh     ;indicates that UART bootloader is on when 0xFF
;------------------------------
;bootloader shadow registers for high interrupt
STATUS_H    EQU     0170h
WREG_H      EQU     0171h
BSR_H       EQU     0172h
PIR1_H      EQU     0173h
PIR4_H      EQU     0174h
PIR5_H      EQU     0175h
CANSTAT_H   EQU     0176h
CANCON_H    EQU     0177h
FSR0L_H     EQU     0178h
FSR0H_H     EQU     0179h
FSR1L_H     EQU     017Ah
FSR1H_H     EQU     017Bh
TABLAT_H    EQU     017Ch
TBLPTRL_H   EQU     017Dh
TBLPTRH_H   EQU     017Eh
TBLPTRU_H   EQU     017Fh
INTCON_H    EQU     0180h
EECON1_H    EQU     0181h
EEDATA_H    EQU     0182h
EEADRH_H    EQU     0183h
EEADR_H     EQU     0184h
TRISA_H     EQU     0185h
ADCON2_H    EQU     0186h
ADCON1_H    EQU     0187h
ADCON0_H    EQU     0188h
ANCON0_H    EQU     0189h
ADRESL_H    EQU     018Ah
ADRESH_H    EQU     018Bh
RCSTA1_H    EQU     018Ch
TXSTA1_H    EQU     018Dh
PMD1_H      EQU     018Eh
COMSTAT_H   EQU     018Fh
;------------------------------
;bootloader shadow registers for low interrupt
STATUS_L    EQU     0190h
WREG_L      EQU     0191h
BSR_L       EQU     0192h
PIR1_L      EQU     0193h
PIR4_L      EQU     0194h
PIR5_L      EQU     0195h
CANSTAT_L   EQU     0196h
CANCON_L    EQU     0197h
FSR0L_L     EQU     0198h
FSR0H_L     EQU     0199h
FSR1L_L     EQU     019Ah
FSR1H_L     EQU     019Bh
TABLAT_L    EQU     019Ch
TBLPTRL_L   EQU     019Dh
TBLPTRH_L   EQU     019Eh
TBLPTRU_L   EQU     019Fh
INTCON_L    EQU     01A0h
EECON1_L    EQU     01A1h
EEDATA_L    EQU     01A2h
EEADRH_L    EQU     01A3h
EEADR_L     EQU     01A4h
TRISA_L     EQU     01A5h
ADCON2_L    EQU     01A6h
ADCON1_L    EQU     01A7h
ADCON0_L    EQU     01A8h
ANCON0_L    EQU     01A9h
ADRESL_L    EQU     01AAh
ADRESH_L    EQU     01ABh
RCSTA1_L    EQU     01ACh
TXSTA1_L    EQU     01ADh
PMD1_L      EQU     01AEh
COMSTAT_L   EQU     01AFh
;==============================================================================
;==============================================================================
;==============================================================================
    LIST