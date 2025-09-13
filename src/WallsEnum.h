#include <iostream>
#include <cstdint>     // For std::uint32_t
#include <type_traits> // For std::underlying_type_t (C++14 and later)

enum class enWalls : uint32_t
{
    None = 0,
    Top = 1 << 0,    // Binary 0001 (Decimal 1)
    Right = 1 << 1,  // Binary 0010 (Decimal 2)
    Bottom = 1 << 2, // Binary 0100 (Decimal 4)
    Left = 1 << 3,   // Binary 1000 (Decimal 8)
};

enWalls operator|(enWalls lhs, enWalls rhs)
{
    using T = std::underlying_type<enWalls>::type;
    return static_cast<enWalls>(static_cast<T>(lhs) | static_cast<T>(rhs));
}

enWalls operator&(enWalls lhs, enWalls rhs)
{
    using T = std::underlying_type<enWalls>::type;
    return static_cast<enWalls>(static_cast<T>(lhs) & static_cast<T>(rhs));
}

/**
 * @brief Inverts all bits in a enWalls flag set.
 * @example enWalls p = ~enWalls::Top;
 */
enWalls operator~(enWalls p)
{
    using T = std::underlying_type<enWalls>::type;
    return static_cast<enWalls>(~static_cast<T>(p));
}

enWalls &operator|=(enWalls &lhs, enWalls rhs)
{
    lhs = lhs | rhs;
    return lhs;
}

// === Main Function to Demonstrate Usage ===

int main()
{
    // 1. Start with initial enWalls.
    enWalls user_perms = enWalls::Top | enWalls::Right;
    std::cout << "Initial state: User has Top and Right enWalls." << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;

    // 2. Add a new permission.
    std::cout << "Action: Adding Execute permission..." << std::endl;
    user_perms |= enWalls::Bottom;

    // 3. Check for a single permission.
    if ((user_perms & enWalls::Top) != enWalls::None)
    {
        std::cout << "✔️ Check successful: User has Top permission." << std::endl;
    }

    // 4. Check if ALL required enWalls in a set are present.
    // This is the correct way to check for multiple flags.
    enWalls required = enWalls::Top | enWalls::Right;
    if ((user_perms & required) == required)
    {
        std::cout << "✔️ Check successful: User has BOTH Top and Right enWalls." << std::endl;
    }
    std::cout << "--------------------------------------------------" << std::endl;

    // 5. Remove a permission.
    // To remove a flag, we AND the set with the INVERSE (~) of the flag to remove.
    std::cout << "Action: Removing Right permission..." << std::endl;
    user_perms = user_perms & ~enWalls::Right;

    // 6. Check again for the removed permission.
    if ((user_perms & enWalls::Right) != enWalls::None)
    {
        std::cout << "❌ Check failed: User still has Right permission." << std::endl;
    }
    else
    {
        std::cout << "✔️ Check successful: User no longer has Right permission." << std::endl;
    }

    // 7. Check again for the set of required enWalls.
    if ((user_perms & required) == required)
    {
        std::cout << "❌ Check failed: User still has both Top and Right." << std::endl;
    }
    else
    {
        std::cout << "✔️ Check successful: User no longer has the full 'required' set." << std::endl;
    }

    return 0;
}