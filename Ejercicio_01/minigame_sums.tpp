template<Number T>
T MinigameSums::getSumNumber()
{
	T num;
	do
	{
		int range = (NUMBER_MAX_VALUE - NUMBER_MIN_VALUE) * 100 + 1;
		num = static_cast<T>((rand() % range / 100.0f) + NUMBER_MIN_VALUE);

	} while (num == 0 || num == currentNumber || currentSum + num <= 0);
	return num;
}