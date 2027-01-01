/*
 * Copyright © 2018 Christian Persch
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

/* The encryption of the scrollback, as the terminal has it: vtestream.cc's
 * own tests have a pretended one.
 */

#include "config.h"

#include "vtestream.h"
#include "vtestream-base.h"
#include "vtestream-file.h"

#include <string>

static void
test_cipher(void)
{
        auto const boa = reinterpret_cast<VteBoa*>(g_object_new(VTE_TYPE_BOA, nullptr));
        auto plain = std::string{};
        for (auto i = 0; i < 65000; ++i)
                plain.push_back(char(i * 7));

        for (auto const len : {0, 1, 15, 16, 17, 65000}) {
                auto data = plain.substr(0, len) + std::string(VTE_CIPHER_TAG_SIZE, 0);
                _vte_boa_encrypt(boa, 65512, 3, data.data(), len);
                g_assert_true(len < 15 || data.substr(0, len) != plain.substr(0, len));

                // as another overwrite of the same place, as another place, and with one bit changed
                auto other = data;
                g_assert_false(_vte_boa_decrypt(boa, 65512, 4, other.data(), len));
                other = data;
                g_assert_false(_vte_boa_decrypt(boa, 0, 3, other.data(), len));
                other = data;
                other[len / 2] ^= 1;
                g_assert_false(_vte_boa_decrypt(boa, 65512, 3, other.data(), len));

                g_assert_true(_vte_boa_decrypt(boa, 65512, 3, data.data(), len));
                g_assert_true(data.substr(0, len) == plain.substr(0, len));
        }

        // another terminal has another key
        auto const boa2 = reinterpret_cast<VteBoa*>(g_object_new(VTE_TYPE_BOA, nullptr));
        auto data = plain + std::string(VTE_CIPHER_TAG_SIZE, 0);
        _vte_boa_encrypt(boa, 0, 0, data.data(), plain.size());
        g_assert_false(_vte_boa_decrypt(boa2, 0, 0, data.data(), plain.size()));

        g_object_unref(boa);
        g_object_unref(boa2);
}

static void
test_cipher_speed(void)
{
        auto const boa = reinterpret_cast<VteBoa*>(g_object_new(VTE_TYPE_BOA, nullptr));
        auto data = std::string(VTE_BOA_BLOCKSIZE + VTE_CIPHER_TAG_SIZE, 'x');
        auto constexpr const n = 2000;

        g_test_timer_start();
        for (auto i = 0; i < n; ++i)
                _vte_boa_encrypt(boa, 0, i, data.data(), VTE_BOA_BLOCKSIZE);
        auto const mbs = n * double(VTE_BOA_BLOCKSIZE) / 1e6 / g_test_timer_elapsed();
        g_test_maximized_result(mbs, "%.0f MB/s", mbs);

        g_object_unref(boa);
}

int
main(int argc,
     char* argv[])
{
        g_test_init(&argc, &argv, nullptr);

        g_test_add_func("/vte/stream/cipher", test_cipher);
        g_test_add_func("/vte/stream/cipher-speed", test_cipher_speed);

        return g_test_run();
}
