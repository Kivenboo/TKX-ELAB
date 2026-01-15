/**
 * @file bsp.c
 * @author ZC (387646983@qq.com)
 * @brief 
 * @version 0.1
 * @date 2025-08-14
 * 
 * 
 */

 /* ==================== [Includes] ========================================== */

 #include "main.h"
 #include "debug_uart.h"
 #include "../../../elab/common/elab_export.h"
 #include "../../../elab/common/elab_log.h"
 #include "../../../elab/3rd/Shell/shell.h"
 /* ==================== [Defines] ========================================== */
ELAB_TAG("BSP");
/* private config ----------------------------------------------------------- */
#define SHELL_POLL_PERIOD_MS                (10)
#define SHELL_BUFFER_SIZE                   (512)


 /* ==================== [Macros] ============================================ */
 
 /* ==================== [Typedefs] ========================================== */
 
 /* ==================== [Static Prototypes] ========================================== */
static Shell shell_uart;
static char shell_uart_buffer[SHELL_BUFFER_SIZE];
 /* ==================== [Static Variables] ========================================== */
 
 /* ==================== [Static Functions] ================================== */

uint32_t elab_time_ms(void)
{
  return HAL_GetTick();
}

 /* ==================== [Public Functions] ================================== */
 void BSP_Init(void)
 {
  elab_debug_uart_init(921600);
  shell_uart.read=(int16_t (*)(char *, uint16_t))elab_debug_uart_receive;
  shell_uart.write = (int16_t (*)(char *, uint16_t))elab_debug_uart_send;

  shellInit(&shell_uart, shell_uart_buffer, SHELL_BUFFER_SIZE);
	elog_debug("bsp_init");
 }
INIT_EXPORT(BSP_Init, EXPORT_LEVEL_BSP);


static void shell_poll(void)
{
    char byte;
    while (shell_uart.read && shell_uart.read(&byte, 1) == 1)
    {
        shellHandler(&shell_uart, byte);

    }
   
} 

POLL_EXPORT(shell_poll, SHELL_POLL_PERIOD_MS);


