#include "control.h"

void Set_S_shaped(S_value *s)
{
	memset(s,0,sizeof(S_value));//清零数组
	
	uint32_t S_acc_dec = (uint32_t)s -> S_Total * (1 - s -> k) / 2;//加减速阶段的步数
	float T_1245 = (float)S_acc_dec / s -> Vmax;      		       //各个阶段时间
	s -> Jeck = s -> Vmax / (T_1245 * T_1245);     	               //加加速度
	s -> Amax = s -> Jeck * T_1245;                                //加速度最大值
//	s -> Amax = sqrt(Vmax * s -> Jeck);                            //另一种算法
	
	for(int i = 0; i < 5; i++)
	{
		if(i != 2)
		{
			s -> s[i] = S_acc_dec / 2;      //加减速阶段的步数
			s -> dt[i] = T_1245 / s -> s[i];//加减速阶段的每步时间间隔
		}
		else
		{
			s -> s[i] = s -> S_Total - S_acc_dec - S_acc_dec; //匀速阶段步数
		}
	}
}


uint32_t Run_S_shaped(S_value *s)
{
	s -> S_Now++;//步数+1

	//加加速阶段
	if(s -> S_Now <= s -> s[0])
	{
		s -> tt[0] += s -> dt[0];//当前时间
		s -> v[0] = s -> Jeck * s -> tt[0] * s -> tt[0] / 2;//计算当前频率
		return (uint32_t)s -> v[0];
	}

	//减加速阶段
	else if(s -> S_Now <= s -> s[0] + s -> s[1])
	{
		s -> tt[1] += s -> dt[1];//当前时间
		s -> v[1] = s -> v[0] + s -> Amax * s -> tt[1] - s -> Jeck * s -> tt[1] *  s -> tt[1] / 2;//计算当前频率
		return (uint32_t)s -> v[1];
	}

	//匀速阶段
	else if(s -> S_Now <= s -> s[0] + s -> s[1] + s -> s[2])
	{
		s -> tt[2] += s -> dt[2];//当前时间
		s -> v[2] = s -> Vmax;//计算当前频率
		return (uint32_t)s -> v[2];
	}

	//加减速阶段
	else if(s -> S_Now <= s -> s[0] + s -> s[1] + s -> s[2] + s -> s[3])
	{
		s -> tt[3] += s -> dt[3];//当前时间
		s -> v[3] = s -> Vmax - s -> Jeck * s -> tt[3] *  s -> tt[3] / 2;//计算当前频率
		return (uint32_t)s -> v[3];
	}

	//减减速阶段
	else if(s -> S_Now <= s -> s[0] + s -> s[1] + s -> s[2] + s -> s[3] + s -> s[4])
	{
		s -> tt[4] += s -> dt[4];//当前时间
		s -> v[4] = s -> v[3] -  s -> Amax * s -> tt[4] + s -> Jeck * s -> tt[4] *  s -> tt[4] / 2;//计算当前频率
		return (uint32_t)s -> v[4];
	}
	return 120000000;
} 
