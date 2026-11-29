#include <utests/TrivialHelper.h>
#include <tiny/MessageSelect.h>
#include "FixSamples.h"
#include <pe/Measurement.h>
#include <cstring>
#include <sstream>
#include <memory>

using namespace tiny;

class MyProcessor: public ParserDispatcher
{
    protected:

        virtual void unprocessedMessage( raw_enum_t msgType, MessageBase & msg ) override
        {
        }

        virtual void onMessage( MessageMarketDataSnapshotFullRefresh & msg ) override
        {
        }

};

#define REPEAT10(X) X X X X X X X X X X
#define REPEAT100(X) REPEAT10(REPEAT10(X))

const char * execReports100 = REPEAT10( EXAMPLE_EXEC_REPORT );

int main( int args, const char ** argv )
{
    pe::Measurement m;
    m.pinToCpuCore( 3 );
    m.addEvent( pe::EventType::cpuCycles );
    m.addEvent( pe::EventType::hwInstructions );
    m.addEvent( pe::EventType::branchInstructions );
    m.addEvent( pe::EventType::llCacheReadMisses );
    m.addEvent( pe::EventType::branchMisses );
    // m.addEvent( pe::EventType::memory );
    m.initialize( 100 );

    const char * buffer = execReports100;
    std::size_t len = std::strlen( buffer );
    MyProcessor mp;

    HIGHLIGHT( ExecutionReport: Parse and dispatch )
    for( int iter = 0; iter < 2; ++iter )
    {
        const char * cursor = buffer;
        for( int j = 0; j < 10; ++j )
        {
            m.startCapture();
            cursor = mp.parseAndDispatch( cursor, len - ( cursor - buffer ) );
            m.stopCapture();
        }
    }
    m.prepareResults();
    m.printCaptures();
    m.showAverageValues( std::cout );
    m.rewind();

    MessageHeader header;
    MessageExecutionReport er;

    HIGHLIGHT( ExecutionReport: Reset and scan )
    for( int j = 0; j < 10; ++j )
    {
        m.startCapture();
        header.reset();
        er.reset();
        offset_t pos = header.scan( buffer, len );
        pos = er.scan( buffer + pos, len - pos );
        m.stopCapture();
    }
    m.prepareResults();
    m.printCaptures();
    m.showAverageValues( std::cout );
    m.rewind();

    HIGHLIGHT( ExecutionReport: Pure scanSafely )
    for( int j = 0; j < 10; ++j )
    {
        header.reset();
        er.reset();
        m.startCapture();
        offset_t pos = header.scanSafely( buffer, len );
        pos = er.scanSafely( buffer + pos, len - pos );
        m.stopCapture();
    }
    m.prepareResults();
    m.printCaptures();
    m.showAverageValues( std::cout );
    m.rewind();

    HIGHLIGHT( ExecutionReport: Pure scan )
    for( int j = 0; j < 10; ++j )
    {
        header.reset();
        er.reset();
        m.startCapture();
        offset_t pos = header.scan( buffer, len );
        pos = er.scan( buffer + pos, len - pos );
        m.stopCapture();
    }
    m.prepareResults();
    m.printCaptures();
    m.showAverageValues( std::cout );
    m.rewind();

    const std::size_t compIDsSize =  header.getSenderCompID().size() + header.getTargetCompID().size();
    HIGHLIGHT( ExecutionReport: Pure headerless scan )
    for( int j = 0; j < 10; ++j )
    {
        er.reset();
        m.startCapture();
        scanBody( er, buffer, len, compIDsSize, false );
        m.stopCapture();
    }
    m.prepareResults();
    m.printCaptures();
    m.showAverageValues( std::cout );
    m.rewind();

    HIGHLIGHT( ExecutionReport: Pure headerless search )
    for( int j = 0; j < 10; ++j )
    {
        er.reset();
        m.startCapture();
        searchInBody<MessageExecutionReport,field::Symbol,field::Price,field::OrderQty>( er, buffer, len, compIDsSize );
        m.stopCapture();
    }
    m.prepareResults();
    m.printCaptures();
    m.showAverageValues( std::cout );
    m.rewind();

    buffer = EXAMPLE_LARGE_EXEC_REPORT;
    len = std::strlen( buffer );
    HIGHLIGHT( Large ExecutionReport: Pure scan )
    for( int j = 0; j < 10; ++j )
    {
        m.startCapture();
        offset_t pos = header.scan( buffer, len );
        pos = er.scan( buffer + pos, len - pos );
        m.stopCapture();
        header.reset();
        er.reset();
    }
    m.prepareResults();
    m.printCaptures();
    m.showAverageValues( std::cout );
    m.rewind();

    MessageMarketDataSnapshotFullRefresh mdsfr;
    buffer = EXAMPLE_MARKETDATA_FULL_REFRESH;
    len = std::strlen( buffer );
    HIGHLIGHT( MarketDataSnapshotFullRefresh: Pure scan )
    for( int j = 0; j < 10; ++j )
    {
        m.startCapture();
        offset_t pos = header.scan( buffer, len );
        pos = mdsfr.scan( buffer + pos, len - pos );
        m.stopCapture();
        header.reset();
        mdsfr.reset();
    }
    m.prepareResults();
    m.printCaptures();
    m.showAverageValues( std::cout );
    m.rewind();

    HIGHLIGHT( MarketDataSnapshotFullRefresh: Pure scanSafe )
    for( int j = 0; j < 10; ++j )
    {
        m.startCapture();
        offset_t pos = header.scanSafely( buffer, len );
        pos = mdsfr.scanSafely( buffer + pos, len - pos );
        m.stopCapture();
        header.reset();
        mdsfr.reset();
    }
    m.prepareResults();
    m.printCaptures();
    m.showAverageValues( std::cout );
    m.rewind();

    MessageSecurityDefinition secdef;
    buffer = EXAMPLE_SECURITY_DEFINITION;
    len = std::strlen( buffer );
    HIGHLIGHT( MessageSecurityDefinition: Pure scan )
    for( int j = 0; j < 10; ++j )
    {
        m.startCapture();
        offset_t pos = header.scan( buffer, len );
        pos = secdef.scan( buffer + pos, len - pos );
        m.stopCapture();
        header.reset();
        secdef.reset();
    }
    m.prepareResults();
    m.printCaptures();
    m.showAverageValues( std::cout );
    m.rewind();

    HIGHLIGHT(  parseYYYYMMDD(y,m,d))
    std::unique_ptr<unsigned> yyyy = std::make_unique<unsigned>(1);
    std::unique_ptr<unsigned> mm   = std::make_unique<unsigned>(2);
    std::unique_ptr<unsigned> dd   = std::make_unique<unsigned>(3);
    for( int j = 0; j < 100000000; ++j ) { (*yyyy) *= unsigned(1.2*(double)(*mm)); }
    for( int j = 0; j < 10; ++j )
    {
        m.startCapture();
        parseYYYYMMDD( TIMESTAMPS[j], *yyyy, *mm, *dd );
        m.stopCapture();
    }
    m.prepareResults();
    m.printCaptures();
    m.showAverageValues( std::cout );
    m.rewind();

    HIGHLIGHT(  parseYYYYMMDD)
    std::unique_ptr<unsigned> ymd = std::make_unique<unsigned>();
    for( int j = 0; j < 10; ++j )
    {
        m.startCapture();
        *ymd = parseYYYYMMDD( TIMESTAMPS[j] );
        m.stopCapture();
    }
    m.prepareResults();
    m.printCaptures();
    m.showAverageValues( std::cout );
    m.rewind();

    return 0;
}
