// Copyright © 2025 Christian Persch
//
// This library is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published
// by the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This library is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with this library.  If not, see <https://www.gnu.org/licenses/>.

#include "config.h"

#include "fmt-glue.hh"

#include <glib.h>

#include <memory>

#include "glib-glue.hh"

FMT_BEGIN_NAMESPACE

auto
formatter<vte::boxed<std::u32string_view>, char>::format(vte::boxed<std::u32string_view> const& str,
                                                         format_context& ctx) const -> format_context::iterator
{
        return formatter<std::string_view>::format(vte::glib::utf32_to_utf8(str.get()), ctx);
};

auto
formatter<vte::boxed<char32_t>, char>::format(vte::boxed<char32_t> const& boxchar,
                                              format_context& ctx) const -> format_context::iterator
{
        auto const c = boxchar.get();
        auto const printable = g_unichar_isprint(c);

        auto&& it = ctx.out();
        if (printable) [[likely]] {
                char ubuf[8];
                auto const len = g_unichar_to_utf8(c, ubuf);
                if (m_codepoint) {
                        it = format_to(it, "<U+{:04X} {}>",
                                       uint32_t(c),
                                       std::string_view(ubuf, len));
                } else {
                        it = format_to(it, "{}",
                                       std::string_view(ubuf, len));
                }
        } else {
                it = format_to(it, "<U+{:04X}>", uint32_t(c));
        }

        ctx.advance_to(it);
        return it;
}

FMT_END_NAMESPACE
