__COPYRIGHT__
#pragma once
#ifndef DSTHEADERGUARD_MESSAGES_H
#define DSTHEADERGUARD_MESSAGES_H

#include <DSTINCDIR/Fields.h>
#include <DSTINCDIR/Groups.h>
#include <vector>
#include <string_view>

#ifdef FIXPP_GROUPS_CPP_INCLUDE
#include FIXPP_GROUPS_CPP_INCLUDE
#endif

namespace DSTNAMESPACE
{

GetDepthMethod getTagDepthMethodByRawMsgType( raw_enum_t rawMsgType );


#include <DSTINCDIR/Messages.hxx>

// Convenience function for scanning the body of a message skipping the header.
// If the header has more fields than the standard ones, you can use the compIDsSize parameter to skip them as well.
template< typename MSG >
offset_t scanBody( MSG & msg, const char * buffer, unsigned len, offset_t compIDsSize, bool safely = true )
{
    offset_t pos = MinHeaderSize + compIDsSize;
    gotoNextField( buffer, pos );
    pos += MessageHeader::skip( buffer + pos, len - pos );
    pos = safely ? msg.scanSafely( buffer + pos, len - pos ) : msg.scan( buffer + pos, len - pos );
    return pos;
}

template< typename MSG, typename... FIELDS >
offset_t searchInBody( MSG & msg, const char * buffer, unsigned len, offset_t compIDsSize )
{
    offset_t pos = MinHeaderSize + compIDsSize;
    gotoNextField( buffer, pos );
    pos += MessageHeader::skip( buffer + pos, len - pos );
    pos = msg.template search<FIELDS...>( buffer + pos, len - pos );
    return pos;
}

struct FixFormatStyle
{
    const char * messageBegin      ;
    const char * messageEnd        ;
    const char * indent            ;
    const char * groupFirstField   ;
    const char * fieldBegin        ;
    const char * fieldEnd          ;
    const char * headerTagNameStart;
    const char * headerTagNameStop ;
    const char * tagNameStart      ;
    const char * tagNameStop       ;
    const char * tagValueStart     ;
    const char * tagValueStop      ;
    const char * equal             ;
    const char * valueStart        ;
    const char * valueStop         ;
    const char * enumStart         ;
    const char * enumStop          ;
    const char * unknownStart      ;
    const char * unknownStop       ;
};

extern const FixFormatStyle defaultStyle;
extern const FixFormatStyle defaultVerticalStyle;
extern const FixFormatStyle ttyStyle;
extern const FixFormatStyle ttyRgbStyle;
extern const FixFormatStyle ttyRgbRawStyle;
extern const FixFormatStyle ttyRgbSingleLineStyle;

const GetDepthMethod autoIndentFields = (GetDepthMethod)(-1);

std::ostream & fixToHuman( const char * fix, offset_t & pos, std::ostream & os, const FixFormatStyle & style = defaultStyle, GetDepthMethod indentator = nullptr );

unsigned computeChecksum( const char * begin, const char * end );

unsigned parseMessageLength( const char * fix, unsigned & msgTypePos );

// To be used with ostream << operator.
struct fixstr
{
    explicit fixstr( const char * fix, const FixFormatStyle & fstyle = defaultStyle, GetDepthMethod ind = autoIndentFields ): ptr(fix), style(fstyle), indentator{ind} {}
    const char * const ptr;
    const FixFormatStyle & style;
    const GetDepthMethod indentator;
};

const char * getEnumName( const char * fix, int valueOffset );

} // namespace DSTNAMESPACE

inline std::ostream & operator << ( std::ostream & os, const DSTNAMESPACE::fixstr & msg )
{
    DSTNAMESPACE::offset_t pos = 0;
    return DSTNAMESPACE::fixToHuman( msg.ptr, pos, os, msg.style, msg.indentator );
}

#endif /* DSTHEADERGUARD_MESSAGES_H */

