#include <stdio.h>
int tf_check_valid_input_address(char *str_address)
{
	int digits, dots = 0, index = 0, num = 0;
	while (str_address[index] != '\0')
	{
		digits = 0;
		while(digits < 3 && str_address[index] != '\0')
		{
			if (str_address[index] >= '0' && str_address[index] <= '9')
			{
				num = num * 10 + (str_address[index] - '0');
				index++;
				digits++;
				if (num > 255)
					return -1;
			}
			else if (str_address[index] == '.'){
				if (digits == 0)
					return -1;
				index++;
				dots++;
				digits = 0;
				num = 0;}
			else {
				return -1;
				}
		}

	}
	if (dots != 3)
		return -1 ;
	return 0;
}

int main (int c, char **v)
{
	if(c == 1)
		return 0 ;
	int i = tf_check_valid_input_address(v[1]);
	if (i == -1)
	{
		printf("invalid address \n");
	}
	if (i == 0)
		printf("valid address \n");
	return 0 ;
}
