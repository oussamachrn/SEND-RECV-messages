#include <stdio.h>
int tf_check_valid_input_address(char *str)
{
	int digits = 0, dots = 0, index = 0, num = 0;
	while (str[index] != '\0')
	{
		if (str[index] >= '0' && str[index] <= '9')
			{
				num = num * 10 + (str[index] - '0');
				digits++;
				if (digits > 3 || num > 255 )
					return -1;
			}
			else if (str[index] == '.'){
				if (digits == 0)
					return -1;
				dots ++;
				if (dots > 3)
					return -1;
				digits = 0;
				num = 0;	;}
			else {
				return -1;
				}
			index++;

	}
	if (dots != 3 || digits == 0)
		return -1 ;
	return 0;
}
int main(int c , char **v)
{
	if (c == 1)
	{
		return 0 ;
	}
	int V = tf_check_valid_input_address(v[1]);
	printf("%d", V);
	return 0;
}
