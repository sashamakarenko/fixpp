#include <tiny/SenderApi.h>
#include <utests/TrivialHelper.h>

using namespace tiny;

int main( int args, const char ** argv )
{
    using namespace std::chrono_literals;

    CHECK_EQ( width of 0, uintWidth(0U), 1 )
    CHECK_EQ( width of 9, uintWidth(9U), 1 )
    CHECK_EQ( width of 10, uintWidth(10U), 2 )
    CHECK_EQ( width of 99, uintWidth(99U), 2 )
    CHECK_EQ( width of 100, uintWidth(100U), 3 )
    CHECK_EQ( width of 999, uintWidth(999U), 3 )
    CHECK_EQ( width of 1000, uintWidth(1000U), 4 )
    CHECK_EQ( width of 9999, uintWidth(9999U), 4 )
    CHECK_EQ( width of 10000, uintWidth(10000U), 5 )
    CHECK_EQ( width of 99999, uintWidth(99999U), 5 )
    CHECK_EQ( width of 100000, uintWidth(100000U), 6 )
    CHECK_EQ( width of 999999, uintWidth(999999U), 6 )
    CHECK_EQ( width of 1000000, uintWidth(1000000U), 7 )
    CHECK_EQ( width of 9999999, uintWidth(9999999U), 7 )
    CHECK_EQ( width of 10000000, uintWidth(10000000U), 8 )
    CHECK_EQ( width of 99999999, uintWidth(99999999U), 8 )
    CHECK_EQ( width of 100000000, uintWidth(100000000U), 9 )
    CHECK_EQ( width of 999999999, uintWidth(999999999U), 9 )
    CHECK_EQ( width of 3999999999, uintWidth(3999999999U), 10 )

    CHECK_EQ( width of 1000000000,  ulongWidth(1000000000UL), 10 )
    CHECK_EQ( width of 1000000000'0, ulongWidth(1000000000'0UL), 11 )
    CHECK_EQ( width of 1000000000'9, ulongWidth(1000000000'9UL), 11 )
    CHECK_EQ( width of 1000000000'10, ulongWidth(1000000000'10UL), 12 )
    CHECK_EQ( width of 1000000000'99, ulongWidth(1000000000'99UL), 12 )
    CHECK_EQ( width of 1000000000'100, ulongWidth(1000000000'100UL), 13 )
    CHECK_EQ( width of 1000000000'999, ulongWidth(1000000000'999UL), 13 )
    CHECK_EQ( width of 1000000000'1000, ulongWidth(1000000000'1000UL), 14 )
    CHECK_EQ( width of 1000000000'9999, ulongWidth(1000000000'9999UL), 14 )
    CHECK_EQ( width of 1000000000'10000, ulongWidth(1000000000'10000UL), 15 )
    CHECK_EQ( width of 1000000000'99999, ulongWidth(1000000000'99999UL), 15 )
    CHECK_EQ( width of 1000000000'100000, ulongWidth(1000000000'100000UL), 16 )
    CHECK_EQ( width of 1000000000'999999, ulongWidth(1000000000'999999UL), 16 )
    CHECK_EQ( width of 1000000000'1000000, ulongWidth(1000000000'1000000UL), 17 )
    CHECK_EQ( width of 1000000000'9999999, ulongWidth(1000000000'9999999UL), 17 )
    CHECK_EQ( width of 1000000000'10000000, ulongWidth(1000000000'10000000UL), 18 )
    CHECK_EQ( width of 1000000000'99999999, ulongWidth(1000000000'99999999UL), 18 )
    CHECK_EQ( width of 1000000000'100000000, ulongWidth(1000000000'100000000UL), 19 )
    CHECK_EQ( width of 1000000000'999999999, ulongWidth(1000000000'999999999UL), 19 )

    CHECK_EQ( width of 0, smallUintWidth(0U), 1 )
    CHECK_EQ( width of 9, smallUintWidth(9U), 1 )
    CHECK_EQ( width of 10, smallUintWidth(10U), 2 )
    CHECK_EQ( width of 99, smallUintWidth(99U), 2 )
    CHECK_EQ( width of 100, smallUintWidth(100U), 3 )
    CHECK_EQ( width of 999, smallUintWidth(999U), 3 )
    CHECK_EQ( width of 1000, smallUintWidth(1000U), 4 )
    CHECK_EQ( width of 9999, smallUintWidth(9999U), 4 )
    CHECK_EQ( width of 10000, smallUintWidth(10000U), 5 )
    CHECK_EQ( width of 99999, smallUintWidth(99999U), 5 )
    CHECK_EQ( width of 100000, smallUintWidth(100000U), 6 )
    CHECK_EQ( width of 999999, smallUintWidth(999999U), 6 )
    CHECK_EQ( width of 1000000, smallUintWidth(1000000U), 7 )
    CHECK_EQ( width of 9999999, smallUintWidth(9999999U), 7 )

    char buf[1024];
    buf[10] = 0;
    CHECK_EQ( reverse uint2str 0,      std::string_view( reverseUIntToString( buf + 10, 0U ) ), "0" );
    CHECK_EQ( reverse uint2str 1,      std::string_view( reverseUIntToString( buf + 10, 1U ) ), "1" );
    CHECK_EQ( reverse uint2str 12,     std::string_view( reverseUIntToString( buf + 10, 12U ) ), "12" );
    CHECK_EQ( reverse uint2str 120,    std::string_view( reverseUIntToString( buf + 10, 120U ) ), "120" );
    CHECK_EQ( reverse uint2str 123456, std::string_view( reverseUIntToString( buf + 10, 123456U ) ), "123456" );

    buf[20] = 0;
    char * p = reverseUIntToString( buf + 20, 120U ) - FieldMsgSeqNum::INSERTABLE_TAG_WIDTH;
    insert<FieldMsgSeqNum>(p);
    std::cout << p << "\n";

    p = buf;
    p = insert<FieldBeginString>(p);
    p = insert<FieldMsgType>(p);
    p = insert<FieldAccount>(p);
    p = insert<FieldAvgPx>(p);
    *p = 0;
    std::cout << buf << "\n";

    FixBufferStream fixstr( buf );
    fixstr.pushTag<FieldBeginString>().pushTag<FieldBodyLength>().append<FieldAccount>( "trader", 6 ).append<FieldNoLegs>(679);
    *fixstr.end() = 0;
    std::cout << buf << "\n";

    std::cout << MessageExecutionReport::getMessageName() << " " << MessageExecutionReport::getMessageType() << "\n";

    return 0;
}
