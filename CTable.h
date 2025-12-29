

#ifndef LIST2_CTABLE_H
#define LIST2_CTABLE_H



#pragma once
#include <iostream>
#include <string>
using namespace std;

class CNumber {
private:
    int *pi_number;
    int i_length;
    bool b_negative; //yeni sayının negatif mi değil mi ona bakar true= negatif false = pozitif

    // this ile other'ı karşılaştırır (mutlak değer)
    int compareAbs(const CNumber& other) const {
        if (i_length > other.i_length) return 1;
        if (i_length < other.i_length) return -1;
        for (int i = 0; i < i_length; ++i) {
            if (pi_number[i] > other.pi_number[i]) return 1;
            if (pi_number[i] < other.pi_number[i]) return -1;
        }
        return 0; // eşit
    }

    // |a| + |b| (pozitif toplama)
    static CNumber addAbs(const CNumber& a, const CNumber& b) {
        int lenL = a.i_length, lenR = b.i_length;
        int resLen = (lenL > lenR ? lenL : lenR) + 1;

        CNumber res;
        res.i_length = resLen;
        res.pi_number = new int[resLen];

        int i = lenL - 1, j = lenR - 1, k = resLen - 1;
        int carry = 0;
        while (k >= 0) {
            int d1 = (i >= 0 ? a.pi_number[i--] : 0);
            int d2 = (j >= 0 ? b.pi_number[j--] : 0);
            int sum = d1 + d2 + carry;
            res.pi_number[k--] = sum % 10;
            carry = sum / 10;
        }
        res.trimLeadingZeros();
        res.b_negative = false;
        return res;
    }


    // |a| - |b|, varsayım: |a| >= |b|
    static CNumber subtractAbs(const CNumber& a, const CNumber& b) {
        int lenL = a.i_length, lenR = b.i_length;
        CNumber res;
        res.i_length = lenL;
        res.pi_number = new int[lenL];

        int i = lenL - 1, j = lenR - 1, k = lenL - 1;
        int borrow = 0;
        while (k >= 0) {
            int d1 = a.pi_number[i--] - borrow;
            int d2 = (j >= 0 ? b.pi_number[j--] : 0);
            if (d1 < d2) {
                d1 += 10;
                borrow = 1;
            } else {
                borrow = 0;
            }
            res.pi_number[k--] = d1 - d2;
        }
        res.trimLeadingZeros();
        res.b_negative = false;
        return res;
    }

    // int'i basamaklara çevirip diziye yazan yardımcı
    void setFromInt(int val) {
        b_negative = (val < 0);
        if (val < 0) val = -val; // negatifse pozitif hale getir
        if (val==0) {
            delete[] pi_number;
            i_length = 1;
            pi_number = new int[1]; pi_number[0] = 0; //burayı araştır
            b_negative = false;
            return;
        }
        int t=val, len=0;
        while (t>0) {++len; t=t/10;}
        delete[] pi_number;
        i_length=len;
        pi_number = new int[i_length];
        // soldan sağa yaz: 368 -> [3,6,8]
        for (int i=i_length-1; i>=0; --i) {
            pi_number[i] = val%10;
            val=val/10;
        }
    }

    void trimLeadingZeros() {
        if (!pi_number || i_length == 0) return; // eğer sayı yoksa uzunluğu 0 döndür
        int skip = 0;
        while (skip<i_length-1 && pi_number[skip]==0) ++skip;
        if (skip==0) return;
        int newLen=i_length-skip;
        int *tmp = new int[newLen];
        for (int i=0; i<newLen; ++i) tmp[i]=pi_number[skip+i];
        delete[] pi_number;
        pi_number=tmp;
        i_length=newLen;

        if (i_length == 1 && pi_number[0] == 0) b_negative = false;
    }

    // a * tek basamak (0..9)
    static CNumber mulByDigit(const CNumber& a, int d) {
        CNumber res;
        if (d <= 0) { res.setFromInt(0); return res; }
        if (d == 1) { res = a; res.b_negative = false; return res; }

        int len = a.i_length;
        res.i_length = len + 1;
        res.pi_number = new int[res.i_length];
        for (int i = 0; i < res.i_length; ++i) res.pi_number[i] = 0;

        int carry = 0;
        for (int i = len - 1; i >= 0; --i) {
            int p = a.pi_number[i] * d + carry;
            res.pi_number[i + 1] = p % 10;
            carry = p / 10;
        }
        res.pi_number[0] = carry;
        res.trimLeadingZeros();
        res.b_negative = false;
        return res;
    }

    // a * 10 + d (0..9) — rem'i büyütmek için
    static CNumber mul10Add(const CNumber& a, int d) {
        CNumber res;
        res.i_length = a.i_length + 1;
        res.pi_number = new int[res.i_length];
        // a'nın basamaklarını kopyala ve sona yeni basamak ekle
        for (int i = 0; i < a.i_length; ++i) res.pi_number[i] = a.pi_number[i];
        res.pi_number[res.i_length - 1] = d;
        res.trimLeadingZeros();
        res.b_negative = false;
        return res;
    }

    // sıfır kontrolü (yardımcı)
    static bool isZero(const CNumber& x) {
        return (x.i_length == 1 && x.pi_number && x.pi_number[0] == 0);
    }

public:
    CNumber():pi_number(nullptr),i_length(0),b_negative(false) {}
    ~CNumber() { delete[] pi_number; } //Her ihtimale karşı (örneğin ileride constructor değişirse) res’in içindeki
    //belleği temizle her işleme başlamadan önce belleği temizler yer ayarlar osnra işlem yapmaya devam etmemizi sağlar


    //task2= = (const CNumber & other) copy assignment
    CNumber& operator=(const CNumber& other) {
        if (this != &other) {
            delete[] pi_number;
            i_length = other.i_length;
            pi_number = (i_length > 0 ? new int[i_length] : nullptr);//Eğer i_length > 0 ise, yeni bir int dizisi oluştur;
            //değilse, pi_number’ı nullptr yap
            for (int i = 0; i < i_length; ++i) pi_number[i] = other.pi_number[i];
            b_negative = other.b_negative;
        }
        return *this;
    }

    //burda copy constructor oluşturuyoruz
    //Yeni nesne oluşturulurken, pi_number şimdilik boş (nullptr) olsun, ama i_length,
    //other nesnesindeki uzunlukla aynı olsun
    CNumber(const CNumber& other) : pi_number(new int[other.i_length]), i_length(other.i_length), b_negative(other.b_negative) {
        for (int i = 0; i < i_length; ++i) pi_number[i] = other.pi_number[i];
        //for döngüsünü iki numeranında üzerinde gezip görmesi için yaptık ki sayıları bilsin ona göre
        //copy yapsın
    }


    //int assignment
    CNumber& operator=(int val) {
        setFromInt(val);
        return *this;
    }

    //task3
    CNumber operator+(const CNumber& rightSide) const {

        CNumber result;

        // İşaretler aynıysa: |this| + |rightSide|
        if (b_negative == rightSide.b_negative) {
            result = addAbs(*this, rightSide);
            result.b_negative = b_negative; // aynı işaretle
        } else {
            // İşaretler farklıysa: büyük mutlak değerden küçüğü çıkar
            int cmp = compareAbs(rightSide);
            if (cmp == 0) {
                result.setFromInt(0);
                result.b_negative = false;
            } else if (cmp > 0) {
                result = subtractAbs(*this, rightSide); // |this| >= |rightSide|
                result.b_negative = b_negative;
            } else {
                result = subtractAbs(rightSide, *this); // |rightSide| > |this|
                result.b_negative = rightSide.b_negative;
            }
        }

        if (result.i_length == 1 && result.pi_number && result.pi_number[0] == 0)
            result.b_negative = false;
        return result;
    }


    string sToString()const { // burda özel olarak bvelirlemedik zaten pi_number mız var diye
        if (!pi_number || i_length==0) //eğer sayı yoksa 0 döndürür
            return "0";

        string s;
        s.reserve(i_length); //performans için, dizinin uzunluğu kadar yer ayırır
        for (int i= 0; i< i_length; ++i)
            s.push_back(char('0'+pi_number[i]));

        return s;
    }
    CNumber operator-(const CNumber& rightSide) const {
        // rightSide'ın işaretini çevirip toplama kullan
        CNumber tmp(rightSide);               // copy constructor
        // 0'ın işareti asla negatif olmasın
        bool isZero = (tmp.i_length == 1 && tmp.pi_number && tmp.pi_number[0] == 0);
        if (!isZero) {
            tmp.b_negative = !tmp.b_negative; // işareti tersle
        } else {
            tmp.b_negative = false;
        }
        return (*this) + tmp;                 // a - b = a + (-b)
    }
    // ÇARPMA: a * b (büyük sayılar, basamak basamak)
    CNumber operator*(const CNumber& rightSide) const {
        // 0 kontrolü
        bool zeroL = (i_length == 1 && pi_number && pi_number[0] == 0);
        bool zeroR = (rightSide.i_length == 1 && rightSide.pi_number && rightSide.pi_number[0] == 0);
        if (zeroL || zeroR) {
            CNumber z; z.setFromInt(0);
            return z;
        }

        int lenL = i_length, lenR = rightSide.i_length;
        int resLen = lenL + lenR;

        CNumber res;
        res.i_length = resLen;
        res.pi_number = new int[resLen];
        for (int i = 0; i < resLen; ++i) res.pi_number[i] = 0; // başlangıçta sıfırla

        // klasik uzun çarpma: sağdan sola
        for (int i = lenL - 1; i >= 0; --i) {
            int carry = 0;
            for (int j = lenR - 1; j >= 0; --j) {
                int p = pi_number[i] * rightSide.pi_number[j] + res.pi_number[i + j + 1] + carry;
                res.pi_number[i + j + 1] = p % 10;
                carry = p / 10;
            }
            res.pi_number[i] += carry;
        }

        res.trimLeadingZeros();
        // işaret: farklıysa negatif
        res.b_negative = (b_negative != rightSide.b_negative);
        // -0 olmasın
        if (res.i_length == 1 && res.pi_number[0] == 0) res.b_negative = false;
        return res;
    }

    // BÖLME: tam kısmı döndürür (uzun bölme)
    CNumber operator/(const CNumber& rightSide) const {
        // 0'a bölme koruması
        if (isZero(rightSide)) {
            // İstersen burada hata mesajı da basabilirsin.
            CNumber z; z.setFromInt(0);
            return z;
        }
        // |this| < |rightSide| => sonuç 0
        if (compareAbs(rightSide) < 0) {
            CNumber z; z.setFromInt(0);
            return z;
        }

        // mutlaklarla çalış
        CNumber dividend = *this;     dividend.b_negative = false;
        CNumber divisor  = rightSide; divisor.b_negative  = false;

        // bölüm basamak sayısı en fazla dividend kadar olur
        CNumber quotient;
        quotient.i_length = dividend.i_length;
        quotient.pi_number = new int[quotient.i_length];
        for (int i = 0; i < quotient.i_length; ++i) quotient.pi_number[i] = 0;
        quotient.b_negative = (b_negative != rightSide.b_negative);

        // kalan
        CNumber rem; rem.setFromInt(0);

        // uzun bölme: soldan sağa her basamağı indir
        for (int idx = 0; idx < dividend.i_length; ++idx) {
            int bring = dividend.pi_number[idx];          // sıradaki basamak
            rem = mul10Add(rem, bring);                   // rem = rem*10 + bring

            // bu adımın bölüm basamağını (0..9) ikili aramayla bul
            int lo = 0, hi = 9, best = 0;
            while (lo <= hi) {
                int mid = (lo + hi) / 2;
                CNumber prod = mulByDigit(divisor, mid);
                int cmp = prod.compareAbs(rem);
                if (cmp <= 0) { best = mid; lo = mid + 1; } // prod <= rem ise artır
                else { hi = mid - 1; }
            }
            quotient.pi_number[idx] = best;
            if (best > 0) {
                CNumber prod = mulByDigit(divisor, best);
                rem = subtractAbs(rem, prod);             // yeni kalan
            }
        }

        quotient.trimLeadingZeros();
        // -0 önleme
        if (isZero(quotient)) quotient.b_negative = false;
        return quotient;
    }
    // Ekrana basmak için kolaylık
    friend ostream& operator<<(ostream& os, const CNumber& n) {
        if (n.b_negative) {
            if (!(n.i_length==1 && n.pi_number[0]==0)) {
                os << '-';
            }
        }
        for (int i = 0; i < n.i_length; ++i) os << n.pi_number[i];
        return os;
    }
};


#endif //LIST2_CTABLE_H