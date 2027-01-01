/*
 * Copyright © 2019 Christian Persch
 *
 * This library is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "config.h"

#include "charset.hh"
#include "icu-converter.hh"
#include "icu-glue.hh"

static std::unique_ptr<vte::base::CharsetConverter>
make_converter(char const* charset,
               GError** error)
{
        return vte::base::ICUConverter::make(charset, error);
}

extern "C" [[gnu::visibility("default")]]
constinit vte::base::CharsetModule const vte_charset_module{
        .make_converter = make_converter,
        .charsets = vte::base::get_icu_charsets,
        .charset_supported = vte::base::get_icu_charset_supported,
};
