#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
 
#define ESTADO_INIT_CONFIG 0
#define ESTADO_CERRANDO 1
#define ESTADO_ABRIENDO 2
#define ESTADO_ABIERTO 3
#define ESTADO_CERRADO 4
#define ESTADO_ERROR 5
#define ESTADO_PARADO 6
#define ERR_SYS_OK 0
#define ERR_SYS_DLSA 1 //los dos limit switch estan activo
#define ERR_SYS_RT 2 //superado el tiempo de movimiento del motor
#define TIMER_CA_3min 600
#define LSA_ACTIVO 0
#define LSA_NO_ACTIVO 1
#define LSC_ACTIVO 1
 
#define LAMPARA_OFF 0
#define LAMPARA_ERR 1
#define LAMPARA_MOVIMIENTO 3
#define LAMPARA_PARADA 4
 
int EstadoActual = ESTADO_INIT_CONFIG;
int EstadoSiguiente = ESTADO_INIT_CONFIG;
int EstadoAnterior = ESTADO_INIT_CONFIG;
int Func_ESTADO_INIT_CONFIG();
int Error_Code = ERR_SYS_OK;
int Func_ESTADO_CERRANDO(void);
int Func_ESTADO_CERRADO(void);
int Func_ESTADO_ABIERTO(void);
int Func_ESTADO_ABRIENDO(void);
int Func_ESTADO_PARADO(void);
int Func_ESTADO_ERROR(void);
 
void SetupIO(void)
{
 
}
void SetupTimer(void)
{
 
}
void SetupVariables(void)
{
 
}
 
//verifica entradas y salidas cada sierto tiempo
//50ms
void TimerCallBack(void)
{
    cnt_tiempo_ca++;//contador multiplo de 50ms
 
    if(esp_gpio_getval(PIN_LSA) == LSA_ACTIVO)
    {
        io.lsa = LSA_ACTIVO;
    }
    else
    {
        io.lsa = LSA_NO_ACTIVO;
    }
}
struct IO
{
    unsigned int lsa:1;
    unsigned int lsc:1;
    unsigned int ma:1;
    unsigned int mc:1;
    unsigned int ca:1;
    unsigned int cc:1;
    unsigned int pp:1;
    unsigned int lamp:3;
} io;
int main()
{
    if(EstadoSiguiente == ESTADO_INIT_CONFIG)
    {
        EstadoSiguiente = Func_ESTADO_INIT_CONFIG();
    }
    if(EstadoSiguiente == ESTADO_ABIERTO)
    {
        EstadoSiguiente = Func_ESTADO_ABIERTO();
    }
 
    if(EstadoSiguiente == ESTADO_ABRIENDO)
    {
        EstadoSiguiente = Func_ESTADO_ABRIENDO();
    }
 
    if(EstadoSiguiente == ESTADO_CERRADO)
    {
        EstadoSiguiente = Func_ESTADO_CERRADO();
    }
 
    if(EstadoSiguiente == ESTADO_CERRANDO)
    {
        EstadoSiguiente = Func_ESTADO_CERRANDO();
    }
 
    if(EstadoSiguiente == ESTADO_ERROR)
    {
        EstadoSiguiente = Func_ESTADO_ERROR();
    }
 
    if(EstadoSiguiente == ESTADO_PARADO)
    {
        EstadoSiguiente = Func_ESTADO_PARADO();
    }
}
 
int Func_ESTADO_INIT_CONFIG()
{
    //inicializacion del estado
    EstadoAnterior = EstadoActual;
    EstadoActual = ESTADO_INIT_CONFIG;
    SetupIO();
    SetupTimer();
    SetupVariables();
 
    if((io.lsa == LSA_ACTIVO) && (io.lsc == LSC_ACTIVO))
    {
        return ESTADO_ERROR;
    }
 
    if(io.lsc == LSC_ACTIVO)
    {
        return ESTADO_CERRADO;
    }
 
    if(io.lsa == LSA_ACTIVO)
    {
        return ESTADO_ABIERTO;
    }
 
    return ESTADO_ABIERTO;
}
 
int Func_ESTADO_CERRADO()
{
    //inicializacion del estado
    EstadoAnterior = EstadoActual;
    EstadoActual = ESTADO_CERRADO;
    io.mc = MC_OFF;
    io.ma = MC_OFF;
    io.lamp = LAMPARA_OFF;
 
    while(1)
    {
        if(io.pp == PP_ACTIVO)
        {
            io.pp = PP_NO_ACTIVO;
            return ESTADO_ABRIENDO;
        }
    }
}
 
int Func_ESTADO_CERRANDO()
{
 
}
 
int Func_ESTADO_ABRIENDO()
{
 
 
}
 
int Func_ESTADO_ABIERTO()
{
    //inicializacion del estado
    EstadoAnterior = EstadoActual;
    EstadoActual = ESTADO_ABIERTO;
    if(io.ftc == FTC_ACTIVO)
    {
        cnt_tiempo_ca = 0;
    }
 
    if(cnt_tiempo_ca > TIMER_CA_3min)
    {
        error_code = ERR_SYS_RT;
        return ESTADO_ERROR;
    }
}
 
int Func_ESTADO_ERROR()
{
    //inicializacion del estado
    EstadoAnterior = EstadoActual;
    EstadoActual = ESTADO_ERROR;
 
    while(true)
    {
        if(error_code == ERR_SYS_RT)
        {
            io.lamp = LAMP_ERROR;
            //TODO eviar error por MQTT
            while(1);//no hacer nada porque es un error grabe
        }
 
        if(error_code == ERR_SYS_DLSA)
        {
            io.lamp = LAMP_ERROR;
            //TODO eviar error por MQTT
            while(io.lsa == LSA_ACTIVO && io.lsc == LSC_ACTIVO);//no hacer nada porque es un error grabe
            return ESTADO_INIT_CONFIG;
        }
    }
}
 
int Func_ESTADO_PARADO()
{
 
}