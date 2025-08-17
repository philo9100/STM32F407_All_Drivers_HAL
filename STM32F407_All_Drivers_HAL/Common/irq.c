#include "irq.h"
#include "driver_ir_remote_test.h"
#include "driver_ec11_test.h"

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  switch (GPIO_Pin)
  {
  // case IR_Receiver_Pin:
 
    ir_remote_receive_test_irq_handler();  
  //   break;

  case EC11_KEY_Pin:
    ec11_test_key_irq_handler();
    break;

  case EC11_S1_Pin:
    // ec11_test_s2_read_ird_handler();
    // uint8_t s1 = HAL_GPIO_ReadPin(EC11_S1_GPIO_Port, EC11_S1_Pin);
    // uint8_t s2 = HAL_GPIO_ReadPin(EC11_S2_GPIO_Port, EC11_S2_Pin);
    // printf("s1 = %d  s2 = %d\r\n", s1, s2);
    
    ec11_test_s1_irq_handler();
    break;

  default:
    break;
  }
}

