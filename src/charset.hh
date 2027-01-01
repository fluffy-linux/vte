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

#pragma once

#include <glib.h>

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

/* What the terminal wants of a legacy encoding.  The conversion is ICU's, in a
 * library of its own (icu-module.cc), which is opened when a terminal is set
 * to another encoding than UTF-8.
 */

namespace vte::base {

class CharsetDecoder {
public:
        /*
         * eNothing: there is no output character available
         * eSomething: there is an output character available
         * eError: an error occurred; you must call reset()
         */
        enum class Result {
                eNothing   = 0,
                eSomething = 1,
                eError     = 2,
        };

        virtual ~CharsetDecoder() = default;

        virtual Result decode(uint8_t const** sptr,
                              bool flush = false) noexcept = 0;
        virtual void reset() noexcept = 0;
        virtual char32_t codepoint() const noexcept = 0;

        /*
         * pending():
         *
         * Returns whether the converter has output pending (i.e. will produce more
         * output without consuming more input.
         */
        virtual bool pending() const noexcept = 0;

        /* A decoder for the same encoding, or nullptr. */
        virtual std::unique_ptr<CharsetDecoder> clone() const = 0;
};

class CharsetConverter {
public:
        virtual ~CharsetConverter() = default;

        virtual std::string const& charset() const noexcept = 0;
        virtual CharsetDecoder& decoder() noexcept = 0;
        virtual std::string convert(std::string_view const& data) = 0;
};

struct CharsetModule {
        std::unique_ptr<CharsetConverter> (*make_converter)(char const* charset,
                                                            GError** error);
        char** (*charsets)(bool aliases);
        bool (*charset_supported)(char const* charset);
};

#define VTE_CHARSET_MODULE_SYMBOL "vte_charset_module"

/* The module, opened at the first call, or nullptr and @error. */
CharsetModule const* charset_module(GError** error = nullptr);

} // namespace vte::base
