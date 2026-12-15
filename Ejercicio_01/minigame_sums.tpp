template<Number T>
T MinigameSums::getSumNumber()
{
	int range = (NUMBER_MAX_VALUE - NUMBER_MIN_VALUE) * 100 + 1;
	return (rand() % range / 100.0f) + NUMBER_MIN_VALUE;
}