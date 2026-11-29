<com> Generated

#define FIX_FIELD_BEGIN_STRING( STR )

#define FIX_MSG_BEGIN(NAME,TYPE) \
class Message##NAME: public MessageBase\
<nl>{\
<n1><com>  Methods\
<nl>\
<n1>    public:\
<n1>    static const char * getMessageName();\
<n1>    static const std::string & getMessageType();\
<n1>    offset_t scan( const char * fix, unsigned len );\
<n1>    offset_t scanSafely( const char * fix, unsigned len );\
<n1>    template< typename... FIELDS > offset_t select( const char * fix, unsigned len );\
<n1>    template< typename... FIELDS > offset_t search( const char * fix, unsigned len );\
<n1>    static offset_t skip( const char * fix, unsigned len );\
<n1>    void reset();\
<n1>    const char * getFieldValue( tag_t tag ) const;\
<n1>    template< typename FIELD > static constexpr bool hasField();\
<n1>    template< typename FIELD > static constexpr bool isDirectParentOf(){ return false; }\
<n1>    template< typename FIELD > typename FIELD::ValueType get() const;\
<n1>    template< typename... FIELDS > std::tuple<typename FIELDS::ValueType...> getFields() const { std::tuple<typename FIELDS::ValueType...> tpl{}; buildTuple<Message##NAME,0,FIELDS...>(*this,tpl); return tpl; }\
<n1>    template< typename... FIELDS > std::tuple<anyToBool<FIELDS>...> getPresenceOf() const { std::tuple<anyToBool<FIELDS>...> tpl{}; buildPresenceTuple<Message##NAME,0,FIELDS...>(*this,tpl); return tpl; }\
<n1>    bool isFieldSet( tag_t tag ) const;\
<n1>    const char * findBadField() const;\
<n1>    const char * findBadGroup( unsigned & noExpected, unsigned & noReceived ) const;\
<n1>    const char * findBadEnum() const;\
<n1>    static FieldDepth getFieldDepth( raw_tag_t tag );\
<n1>    static const std::vector<tag_t> & getKnownFields();\
<n1>    private: static GetDepthMethod groupGetDepthMethods[];\
<nl>\
<com>   Fields\

#include <src/Common.hxx.pp>

#define FIX_MSG_END \
<nl>    FIX_MSG_FIELD( CheckSum )\
<nl>};

#include <Messages.def>

#undef FIX_MSG_BEGIN
#undef FIX_MSG_END
#undef FIX_MSG_FIELD
#undef FIX_MSG_GROUP

<com> ---------------------------------- isDirectParentOf<field> ---------------------------------

#define FIX_MSG_BEGIN(NAME,TYPE) \
<def> FIXPP_MSG_CLASS Message##NAME

#define FIX_MSG_FIELD(NAME) \
template<> inline constexpr bool FIXPP_MSG_CLASS::isDirectParentOf<Field##NAME>() { return true; }

#define FIX_MSG_GROUP(NAME) \
template<> inline constexpr bool FIXPP_MSG_CLASS::isDirectParentOf<FieldNo##NAME>() { return true; }

#define FIX_MSG_END \
<undef> FIXPP_MSG_CLASS

#include <Messages.def>

#undef FIX_MSG_FIELD
#undef FIX_MSG_BEGIN
#undef FIX_MSG_END
#undef FIX_MSG_GROUP

<com> ---------------------------------- default hasField<field> ---------------------------------

#define FIX_MSG_BEGIN(NAME,TYPE) \
<def> FIXPP_MSG_CLASS Message##NAME \
<nl>template< typename FIELD > inline constexpr bool FIXPP_MSG_CLASS::hasField() { return isDirectParentOf<FIELD>()

#define FIX_MSG_FIELD(NAME) <remove-me>

#define FIX_MSG_GROUP(NAME) or Group##NAME::hasField<FIELD>()

#define FIX_MSG_END ; } \
<nl><undef> FIXPP_MSG_CLASS

#include <Messages.def>

#undef FIX_MSG_FIELD
#undef FIX_MSG_BEGIN
#undef FIX_MSG_END
#undef FIX_MSG_GROUP

<com> ---------------------------------- ParserDispatcher ---------------------------------

#define FIX_MSG_FIELD(NAME) <remove-me>
#define FIX_MSG_GROUP(NAME) <remove-me>
#define FIX_MSG_END <remove-me>

<nl>
class ParserDispatcher
{
   public:

     virtual const char * parseAndDispatch( const char * buf, unsigned len, bool resetMessage = true );

   protected:

     ParserDispatcher();

     virtual ~ParserDispatcher() = 0;

     virtual void onUnknownMessage( raw_enum_t msgType );

     virtual bool ignoreMessage( raw_enum_t msgType ) const;

     virtual void unprocessedMessage( raw_enum_t msgType, MessageBase & msg );

     inline MessageHeader & getCurrentHeader() { return _msgHeader; }

<t2> <com> dispatching
#define FIX_MSG_BEGIN(NAME,TYPE) \
<com> on-message-begin-TYPE\
<com> After generation one can sed this out if TYPE is not incoming message\
<n2> virtual void onMessage( Message##NAME & msg );\
<com> on-message-end-TYPE

#include <Messages.def>

   private:

#undef FIX_MSG_BEGIN

#define FIX_MSG_BEGIN(NAME,TYPE) \
 <t2> Message##NAME _msg##NAME;

#include <Messages.def>

};

#undef FIX_MSG_FIELD
#undef FIX_MSG_BEGIN
#undef FIX_MSG_END
#undef FIX_MSG_GROUP

<com> -------------------------------------- convenience message namespace ----------------------------------------

#define FIX_FIELD_BEGIN_STRING( STR )

#define FIX_MSG_BEGIN(NAME,TYPE) \
typedef Message##NAME NAME;

#define FIX_MSG_FIELD(NAME)
#define FIX_MSG_GROUP(NAME)
#define FIX_MSG_END

namespace message
{
#include <Messages.def>
}

#undef FIX_MSG_BEGIN
#undef FIX_MSG_END
#undef FIX_MSG_FIELD
#undef FIX_MSG_GROUP
