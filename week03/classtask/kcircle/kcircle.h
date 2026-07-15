#ifndef _KCIRCLE_H_
#define _KCIRCLE_H_

const float PI = 3.1415926;

class KCircle
{
public:
	KCircle();
	explicit KCircle(float radius);
	float getSquare() const;
	float getCircumference() const;

protected:
	float m_radius;
};

#endif
