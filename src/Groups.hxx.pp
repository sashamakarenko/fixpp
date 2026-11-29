<com> Generated

#define FIX_MSG_GROUP_BEGIN( NAME, FIRST_FIELD )\
class Group##NAME : public MessageBase\
<nl>{\
<n1><com>  Methods\
<n1>    public:\
<n1>    Group##NAME();\
<n1>    typedef std::vector<Group##NAME> Array;\
<n1>    void reset();\
<n1>    static const char * getMessageName();\
<n1>    static offset_t scan( Array & arr, const char * fix, unsigned len );\
<n1>    static offset_t scanSafely( Array & arr, const char * fix, unsigned len, unsigned & groupCount, const char * & badFieldPtr );\
<n1>    template< typename... FIELDS > static offset_t select( Array & arr, const char * fix, unsigned len );\
<n1>    static offset_t skip( const char * fix, unsigned len );\
<n1>    const char * getFieldValue( unsigned tag ) const;\
<n1>    template< typename FIELD > static constexpr bool hasField();\
<n1>    template< typename FIELD > static constexpr bool isDirectParentOf(){ return false; }\
<n1>    template< typename FIELD > typename FIELD::ValueType get() const;\
<n1>    template< typename... FIELDS > std::tuple<typename FIELDS::ValueType...> getFields() const { std::tuple<typename FIELDS::ValueType...> tpl{}; buildTuple<Group##NAME,0,FIELDS...>(*this,tpl); return tpl; }\
<n1>    template< typename... FIELDS > std::tuple<anyToBool<FIELDS>...> getPresenceOf() const { std::tuple<anyToBool<FIELDS>...> tpl{}; buildPresenceTuple<Group##NAME,0,FIELDS...>(*this,tpl); return tpl; }\
<n1>    bool isFieldSet( tag_t tag ) const;\
<n1>    const char * findBadField() const;\
<n1>    const char * findBadGroup( unsigned & noExpected, unsigned & noReceived ) const;\
<n1>    const char * findBadEnum() const;\
<n1>    static FieldDepth getFieldDepth( raw_tag_t tag );\
<n1>    static const std::vector<unsigned> & getKnownFields();\
<n1>    private: static GetDepthMethod groupGetDepthMethods[];\
<n1>    FIX_MSG_FIELD(FIRST_FIELD)\

#include <src/Common.hxx.pp>

#define FIX_MSG_GROUP_END \
<nl>};

#include <Groups.def>

#undef FIX_MSG_GROUP_BEGIN
#undef FIX_MSG_FIELD
#undef FIX_MSG_GROUP_END
#undef FIX_MSG_GROUP

<com> ---------------------------------- isDirectParentOf<field> ---------------------------------

#define FIX_MSG_GROUP_BEGIN(NAME,FIRST_FIELD) \
<def> FIXPP_MSG_CLASS Group##NAME

#define FIX_MSG_FIELD(NAME) \
template<> inline constexpr bool FIXPP_MSG_CLASS::isDirectParentOf<Field##NAME>() { return true; }

#define FIX_MSG_GROUP(NAME) \
template<> inline constexpr bool FIXPP_MSG_CLASS::isDirectParentOf<FieldNo##NAME>() { return true; }

#define FIX_MSG_GROUP_END \
<undef> FIXPP_MSG_CLASS

#include <Groups.def>

#undef FIX_MSG_GROUP_BEGIN
#undef FIX_MSG_FIELD
#undef FIX_MSG_GROUP_END
#undef FIX_MSG_GROUP

<com> ---------------------------------- default hasField<field> ---------------------------------

#define FIX_MSG_GROUP_BEGIN(NAME,FIRST_FIELD) \
<def> FIXPP_MSG_CLASS Group##NAME \
<nl>template<> inline constexpr bool FIXPP_MSG_CLASS::isDirectParentOf<Field##FIRST_FIELD>() { return true; }\
<nl>template< typename FIELD > inline constexpr bool FIXPP_MSG_CLASS::hasField() { return isDirectParentOf<FIELD>()

#define FIX_MSG_FIELD(NAME) <remove-me>

#define FIX_MSG_GROUP(NAME) or Group##NAME::hasField<FIELD>()

#define FIX_MSG_GROUP_END ; } \
<nl><undef> FIXPP_MSG_CLASS

#include <Groups.def>

#undef FIX_MSG_GROUP_BEGIN
#undef FIX_MSG_FIELD
#undef FIX_MSG_GROUP_END
#undef FIX_MSG_GROUP

