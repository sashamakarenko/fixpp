__COPYRIGHT__

#include <DSTINCDIR/Messages.h>

namespace DSTNAMESPACE
{

template<typename T, typename ...Types>
constexpr bool wanted()
{
    return ( std::is_same<T,Types>() or ... );
};

struct AllFields: FieldBase
{
};

template< typename FIELD >
struct StopOn: FieldBase
{
    static_assert( std::is_base_of_v<FieldBase,FIELD> or std::is_same_v<FIELD,AllFields>, "not a Field type" ); 
    using StopOnType    = bool;
    using BaseFieldType = FIELD;
};

template< typename MSG, typename FIELD >
struct isStopOn
{
    template< typename STOP > static constexpr char test( typename STOP::StopOnType )
    {
        static_assert( MSG::template isDirectParentOf<typename FIELD::BaseFieldType>(), "StopOn unknown field" );
        return true;
    }
    template< typename >      static constexpr int test( ... );
    static constexpr bool value = sizeof( test<FIELD>(true) ) == 1;
};

template< typename MSG, typename FIELD >
struct acceptInSelect
{
    static constexpr bool value = MSG::template hasField<FIELD>() or isStopOn<MSG,FIELD>::value;
};

template< typename MSG >
struct acceptInSelect< MSG, AllFields >
{
    static constexpr bool value = true;
};

#include <DSTINCDIR/GroupSelect.hxx>

#include <DSTINCDIR/MessageSelect.hxx>


} // namespace DSTNAMESPACE
