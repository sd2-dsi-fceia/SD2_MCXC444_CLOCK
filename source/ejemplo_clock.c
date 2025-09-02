/* Copyright 2019, DSI FCEIA UNR - Sistemas Digitales 2
 *    DSI: http://www.dsi.fceia.unr.edu.ar/
 * Copyright 2025, Prof. Ing. Daniel Márquez
 * Copyright 2019, Esteban Almiron
 * Copyright 2019, Gustavo Muro
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from this
 *    software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 */

/*==================[inclusions]=============================================*/
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "board.h"
#include "fsl_debug_console.h"
#include "clock_config.h"
#include "fsl_smc.h"
#include "SD2_board.h"
#include "key.h"
#include "power_mode_switch.h"


#include "fsl_common.h"
#include "fsl_smc.h"
#include "fsl_llwu.h"
#include "fsl_rcm.h"
#include "fsl_lptmr.h"
#include "fsl_port.h"






/*==================[macros and definitions]=================================*/

/*==================[internal data declaration]==============================*/
static uint32_t timeDown1ms;

/*==================[internal functions declaration]=========================*/

/*==================[internal data definition]===============================*/

/*==================[external data definition]===============================*/

/*==================[internal functions definition]==========================*/

/*==================[external functions definition]==========================*/


/*! @brief Show current power mode. */
/*
void APP_ShowPowerMode(smc_power_state_t currentPowerState)
{
    switch (currentPowerState)
    {
        case kSMC_PowerStateRun:
            PRINTF("    Power mode: RUN\r\n");
            break;
        case kSMC_PowerStateVlpr:
            PRINTF("    Power mode: VLPR\r\n");
            break;
        default:
            PRINTF("    Power mode wrong\r\n");
            break;
    }
}
*/

int main(void) {

	uint32_t freq = 0;
	smc_power_state_t currentPowerState;

	PRINTF("\r\n####################  Ejemplo Clock - SD2 ####################\n\r\n");

	currentPowerState = SMC_GetPowerModeState(SMC);
	APP_ShowPowerMode(currentPowerState);
	PRINTF("    Clock luego del Reset (FEI)\n");

	freq = CLOCK_GetFreq(kCLOCK_CoreSysClk);
	PRINTF("    Core Clock = %dHz \r\r", freq);

	/* Init board hardware. */
    BOARD_InitBootClocks();

    /* Se habilita la posibilidad de operar con todos los modos de bajo consumo */
    SMC_SetPowerModeProtection(SMC, kSMC_AllowPowerModeAll);

    PRINTF("    Clock a max. frec. (PEE)\n");
    freq = CLOCK_GetFreq(kCLOCK_CoreSysClk);
    PRINTF("    Core Clock = %dHz \r\r", freq);


    BOARD_InitHardware();
    board_init();
    key_init();

    /* Init FSL debug console. */
    BOARD_InitDebugConsole();


    /* inicializa interrupción de systick cada 1 ms */
    SysTick_Config(SystemCoreClock / 1000U);

    while(1) {

    	if (timeDown1ms == 0)
    	{
    		timeDown1ms = 100;
    		board_setLed(BOARD_LED_ID_ROJO, BOARD_LED_MSG_TOGGLE);
    	}

    	if (key_getPressEv(BOARD_SW_ID_2))
    	{
    		board_setLed(BOARD_LED_ID_AZUL, BOARD_LED_MSG_TOGGLE);

    		APP_PowerModeSwitch(kSMC_PowerStateVlpr, kAPP_PowerModeRun);


    		currentPowerState = SMC_GetPowerModeState(SMC);
    		APP_ShowPowerMode(currentPowerState);

    		freq = CLOCK_GetFreq(kCLOCK_CoreSysClk);
    		PRINTF("    Core Clock = %dHz \r\r", freq);
    	}

    	if (key_getPressEv(BOARD_SW_ID_3))
		{

    		board_setLed(BOARD_LED_ID_VERDE, BOARD_LED_MSG_TOGGLE);
    		APP_PowerModeSwitch(kSMC_PowerStateRun, kAPP_PowerModeVlpr);

    		currentPowerState = SMC_GetPowerModeState(SMC);
    		APP_ShowPowerMode(currentPowerState);

    		freq = CLOCK_GetFreq(kCLOCK_CoreSysClk);
    		PRINTF("    Core Clock = %dHz \r\r", freq);
		}
    }

    return 0;
}

void SysTick_Handler(void)
{
	if (timeDown1ms)
		timeDown1ms--;

    key_periodicTask1ms();
}

/*==================[end of file]============================================*/

