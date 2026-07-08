#include "stm32f10x.h"
#include "motor.h"
#include "PWM.h"
#include "bluet.h"

// 指令定义
#define CMD_FORWARD   'G'
#define CMD_BACKWARD  'K'
#define CMD_LEFT      'H'
#define CMD_RIGHT     'J'
#define CMD_STOP      'T'      // 新增停车命令
#define CMD_SPEED_UP  '1'      // 注意：蓝牙发送"01"时实际是两个字符
#define CMD_SPEED_DOWN '2'     // 需要处理两个字节的情况

static uint8_t lastCommand = 0;
static uint8_t cmdBuffer[2] = {0};
static uint8_t bufferIndex = 0;

void ProcessCommand(uint8_t cmd)
{
    switch(cmd)
    {
        case CMD_FORWARD:
            Motor_Forward();
            lastCommand = cmd;
            break;
        case CMD_BACKWARD:
            Motor_Backward();
            lastCommand = cmd;
            break;
        case CMD_LEFT:
            Motor_Left();
            lastCommand = cmd;
            break;
        case CMD_RIGHT:
            Motor_Right();
            lastCommand = cmd;
            break;
        case CMD_STOP:      // 新增停车处理
            Motor_Stop();
            lastCommand = cmd;
            break;
        default:
            // 其他指令不处理
            break;
    }
}

void ProcessSpeedCommand(uint8_t cmd1, uint8_t cmd2)
{
    if(cmd1 == '0')
    {
        switch(cmd2)
        {
            case '1':  // "01" 加速
                PWM_SpeedUp();
                break;
            case '2':  // "02" 减速
                PWM_SpeedDown();
                break;
            default:
                break;
        }
    }
}

int main(void)
{
    // 初始化各模块
    Motor_Init();
    PWM_Init();
    BT_Init(9600);
    
    // 设置初始速度
    PWM_SetSpeed(50);
    
    // 初始状态停止（停车）
    Motor_Stop();
    
    while(1)
    {
        uint8_t cmd = BT_GetCommand();
        
        if(cmd != 0)
        {
            // 处理单字符指令 (G, K, H, J, T)
            if(cmd == CMD_FORWARD || cmd == CMD_BACKWARD || 
               cmd == CMD_LEFT || cmd == CMD_RIGHT || cmd == CMD_STOP)
            {
                ProcessCommand(cmd);
                bufferIndex = 0;  // 清空缓冲区
            }
            // 处理双字符速度指令
            else if(cmd >= '0' && cmd <= '9')
            {
                cmdBuffer[bufferIndex++] = cmd;
                if(bufferIndex >= 2)
                {
                    ProcessSpeedCommand(cmdBuffer[0], cmdBuffer[1]);
                    bufferIndex = 0;
                }
            }
            else
            {
                bufferIndex = 0;
            }
        }
    }
}