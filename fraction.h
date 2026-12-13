#ifndef FRACTION_H
#define FRACTION_H

/*
 * fraction.h
 * A simple, header-only rational number library.
 * June 27th 2026
 */
#include<iostream>
#include<stdexcept>
#include<cmath>
#include<algorithm>
namespace detail{
inline long long GCD(long long sa,long long sb){
	long long a=std::abs(std::max(sa,sb));
	long long b=std::abs(std::min(sa,sb));
	while(b){
		long long c=a%b;
		a=b;
		b=c;
	}
	return a;
}
}
namespace math{
class fraction{
	public:
	long long numerator;
	long long denominator;
	fraction(long long a,long long b):numerator(a),denominator(b){
		if(denominator==0){
			throw std::runtime_error("denominator can`t be 0");
		}
		simplify();
	}
	void simplify(){
    	long long n=detail::GCD(numerator,denominator);
    	numerator/=n;
    	denominator/=n;
    	if(denominator<0){
        	denominator=-denominator;
        	numerator=-numerator;
	    }
	}
	double decimal()const{
    	return numerator/(long double)denominator;
	}
	fraction& operator+=(const fraction& rhs);
	fraction& operator-=(const fraction& rhs);
	fraction& operator*=(const fraction& rhs);
	fraction& operator/=(const fraction& rhs);
    fraction& operator++();
    fraction operator++(int);
	~fraction()=default;
};
inline fraction operator+(const fraction& lhs, const fraction& rhs) {
    long long n=lhs.numerator*rhs.denominator+rhs.numerator*lhs.denominator;
    long long d=lhs.denominator*rhs.denominator;
    return fraction(n,d);
}
inline fraction operator-(const fraction& lhs, const fraction& rhs) {
    long long n=lhs.numerator*rhs.denominator-rhs.numerator*lhs.denominator;
    long long d=lhs.denominator*rhs.denominator;
    return fraction(n,d);
}
inline fraction operator*(const fraction& lhs, const fraction& rhs) {
    long long n=lhs.numerator*rhs.numerator;
    long long d=lhs.denominator*rhs.denominator;
    return fraction(n,d);
}
inline fraction operator/(const fraction& lhs, const fraction& rhs) {
	if(rhs.numerator==0)throw std::runtime_error("division by zero fraction");
    long long n=lhs.numerator*rhs.denominator;
    long long d=lhs.denominator*rhs.numerator;
    return fraction(n,d);
}
inline fraction& fraction::operator+=(const fraction& rhs) {
    numerator=numerator*rhs.denominator+rhs.numerator*denominator;
    denominator*=rhs.denominator;
    simplify();
    return *this;
}
inline fraction& fraction::operator-=(const fraction& rhs) {
    numerator=numerator*rhs.denominator-rhs.numerator*denominator;
    denominator*=rhs.denominator;
    simplify();
    return *this;
}
inline fraction& fraction::operator*=(const fraction& rhs) {
    numerator*=rhs.numerator;
    denominator*=rhs.denominator;
    simplify();
    return *this;
}
inline fraction& fraction::operator/=(const fraction& rhs) {
	if(rhs.numerator==0)throw std::runtime_error("division by zero fraction");
    numerator*=rhs.denominator;
    denominator*=rhs.numerator;
    simplify();
    return *this;
}
inline fraction& fraction::operator++(){
    numerator+=denominator;
    simplify();
    return *this;
}
inline fraction fraction::operator++(int){
    fraction old=*this;
    ++(*this);
    return old;
}
inline bool operator==(const fraction& a,const fraction& b){
    return a.numerator==b.numerator&&a.denominator==b.denominator;
}
inline bool operator<(const fraction& a,const fraction& b){
    return a.numerator*b.denominator<b.numerator*a.denominator;
}
inline bool operator>(const fraction& a,const fraction& b){
    return a.numerator*b.denominator>b.numerator*a.denominator;
}
inline bool operator<=(const fraction& a,const fraction& b){
    return !(a.numerator*b.denominator>b.numerator*a.denominator);
}
inline bool operator>=(const fraction& a,const fraction& b){
    return !(a.numerator*b.denominator<b.numerator*a.denominator);
}
inline bool operator!=(const fraction& a,const fraction& b){
	return !(a==b);
}
inline std::ostream& operator<<(std::ostream& os,const fraction& f){
    os<<f.numerator;
    if(f.denominator!=1)os<<'/'<<f.denominator;
    return os;
}
}
#endif
