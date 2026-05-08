// file      : common/relationship/points-to/test.hxx
// license   : GNU GPL v2; see accompanying LICENSE file

// @@ TODO Don't forget to prefix GH issue number with '#' in the commit
//         message before the merge.

#ifndef TEST_HXX
#define TEST_HXX

#include <memory>  // std::shared_ptr
#include <vector>
#include <string>
#include <cstddef> // std::size_t
#include <utility> // std::move()

#include <odb/core.hxx>

// Note that besides tests for points_to-based object relationship we also add
// similar tests for pointer-based relationship, to make sure the behavior is
// consistent.
//

// Composite id.
//
#pragma db value
struct comp
{
  comp () {}
  comp (int n, std::string s): num (n), str (std::move (s)) {}

  int num = 0;
  std::string str;
};

inline bool
operator== (const comp& x, const comp& y)
{
  return x.num == y.num && x.str == y.str;
}

inline bool
operator!= (const comp& x, const comp& y)
{
  return !(x == y);
}

inline bool
operator< (const comp& x, const comp& y)
{
  return x.num != y.num ? x.num < y.num : x.str < y.str;
}

// Test column constraints generation for container members (regression for GH
// issue #9).
//
#pragma db namespace table("t1_") pointer(std::shared_ptr)
namespace test1
{
  // Simple id.
  //
  #pragma db namespace table("s_")
  namespace simple_id
  {
    #pragma db object
    struct obj
    {
      obj () {}
      obj (int i): id (i) {}

      #pragma db id
      int id;

      #pragma db points_to(obj)
      std::vector<int> ids;

      std::vector<std::shared_ptr<obj>> objs;
    };
  }

  // Composite id.
  //
  #pragma db namespace table("c_")
  namespace composite_id
  {
    #pragma db object
    struct obj
    {
      obj () {}
      obj (int n, std::string s): id (n, std::move (s)) {}

      #pragma db id
      comp id;

      #pragma db points_to(obj)
      std::vector<comp> ids;

      std::vector<std::shared_ptr<obj>> objs;
    };
  }

  // Return true if the objects match shallowly (for the referenced objects
  // only ids are being matched).
  //
  template <typename T>
  inline auto
  operator== (const T& x, const T& y)
    -> decltype (x.id == y.id && x.ids == y.ids && x.objs == y.objs)
  {
    if (x.id == y.id && x.ids == y.ids && x.objs.size () == y.objs.size ())
    {
      for (std::size_t i (0); i != x.objs.size (); ++i)
      {
        const std::shared_ptr<T>& xo (x.objs[i]);
        const std::shared_ptr<T>& yo (y.objs[i]);

        if ((xo == nullptr) != (yo == nullptr) ||
            (xo != nullptr && xo->id != yo->id))
        {
          return false;
        }
      }

      return true;
    }
    else
      return false;
  }
}

#endif // TEST_HXX
