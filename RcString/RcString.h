#pragma once

#include <ostream>
#include <vector>

class RcString {
    public:
        class ref {
            public:
                operator char() const;
                ref& operator=(const char c);
                ref& operator=(const ref& r);

            private:
                friend class RcString;
                ref(RcString& rcs, int i);
                RcString& rcs;
                int i;
        };

        RcString();
        RcString(const RcString& rcs);
        RcString(const char* s);
        ~RcString();

        int length() const;
        int getRefCount() const;

        RcString& operator=(const RcString& rcs);
        char operator[](int i) const;
        ref operator[](int i);
        RcString& operator+=(const RcString& other);
        friend std::ostream& operator<<(std::ostream& os, const RcString& s);

    private:
        struct RcStringData {
            RcStringData();
            RcStringData(const RcStringData& data);

            int rc;
            std::vector<char> s;
        };

        void release();
        void detach();
        void checkIndex(int i) const;

        RcStringData* data;

};

RcString operator+(const RcString& a, const RcString& b);
bool operator==(const RcString& a, const RcString& b);
bool operator!=(const RcString& a, const RcString& b);
