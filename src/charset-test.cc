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

/* A program that links neither libvte nor ICU opens the module. */

#include "config.h"

#include "charset.hh"

using vte::base::CharsetDecoder;

static void
test_charset(void)
{
        GError* error = nullptr;
        auto const module = vte::base::charset_module(&error);
        g_assert_no_error(error);
        g_assert_nonnull(module);

        g_assert_true(module->charset_supported("ISO-8859-15"));
        g_assert_false(module->charset_supported("no such thing"));
        auto const names = module->charsets(false);
        g_assert_cmpuint(g_strv_length(names), >, 100);
        g_strfreev(names);

        g_assert_null(module->make_converter("no such thing", &error).get());
        g_assert_error(error, G_CONVERT_ERROR, G_CONVERT_ERROR_NO_CONVERSION);
        g_clear_error(&error);

        auto const converter = module->make_converter("ISO-8859-15", &error);
        g_assert_no_error(error);
        g_assert_true(converter->charset() == "ISO-8859-15");
        g_assert_true(converter->convert("10 \u20ac") == "10 \xa4");

        auto& decoder = converter->decoder();
        auto const other = decoder.clone();
        for (auto const d : {&decoder, other.get()}) {
                uint8_t const euro = 0xa4;
                auto ptr = &euro;
                g_assert_true(d->decode(&ptr) == CharsetDecoder::Result::eSomething);
                g_assert_cmpuint(d->codepoint(), ==, 0x20ac);
                g_assert_false(d->pending());
                d->reset();
        }
}

int
main(int argc,
     char* argv[])
{
        g_test_init(&argc, &argv, nullptr);

        g_test_add_func("/vte/charset", test_charset);

        return g_test_run();
}
