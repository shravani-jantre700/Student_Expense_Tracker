#include <gtest/gtest.h>
#include <string>

extern "C"
{
    #include "validation.h"
}

/* 1. Valid expense amount */
TEST(ValidationTest, ValidAmount)
{
    EXPECT_EQ(isValidAmount(150.00), 1);
}

/* 2. Zero amount is invalid */
TEST(ValidationTest, ZeroAmount)
{
    EXPECT_EQ(isValidAmount(0.00), 0);
}

/* 3. Negative amount is invalid */
TEST(ValidationTest, NegativeAmount)
{
    EXPECT_EQ(isValidAmount(-50.00), 0);
}

/* 4. Maximum allowed amount */
TEST(ValidationTest, MaximumAmount)
{
    EXPECT_EQ(isValidAmount(1000000000.00), 1);
}

/* 5. Amount above maximum is invalid */
TEST(ValidationTest, AmountAboveMaximum)
{
    EXPECT_EQ(isValidAmount(1000000001.00), 0);
}

/* 6. Valid date */
TEST(ValidationTest, ValidDate)
{
    EXPECT_EQ(isValidDate(20261218), 1);
}

/* 7. Invalid date */
TEST(ValidationTest, InvalidDate)
{
    EXPECT_EQ(isValidDate(20260230), 0);
}

/* 8. Valid leap year date */
TEST(ValidationTest, ValidLeapYearDate)
{
    EXPECT_EQ(isValidDate(20240229), 1);
}

/* 9. Invalid leap year date */
TEST(ValidationTest, InvalidLeapYearDate)
{
    EXPECT_EQ(isValidDate(20230229), 0);
}

/* 10. Invalid month */
TEST(ValidationTest, InvalidMonth)
{
    EXPECT_EQ(isValidDate(20261310), 0);
}

/* 11. Valid category */
TEST(ValidationTest, ValidCategory)
{
    EXPECT_EQ(isValidCategory(1), 1);
}

/* 12. Invalid category */
TEST(ValidationTest, InvalidCategory)
{
    EXPECT_EQ(isValidCategory(9), 0);
}

/* 13. Valid description */
TEST(ValidationTest, ValidDescription)
{
    EXPECT_EQ(isValidDescription("Lunch at college"), 1);
}

/* 14. Empty description */
TEST(ValidationTest, EmptyDescription)
{
    EXPECT_EQ(isValidDescription(""), 0);
}

/* 15. Null description */
TEST(ValidationTest, NullDescription)
{
    EXPECT_EQ(isValidDescription(nullptr), 0);
}

/* 16. Maximum length description */
TEST(ValidationTest, MaximumLengthDescription)
{
    std::string description(50, 'A');

    EXPECT_EQ(isValidDescription(description.c_str()), 1);
}

/* 17. Description exceeding maximum length */
TEST(ValidationTest, DescriptionExceedingMaximumLength)
{
    std::string description(51, 'A');

    EXPECT_EQ(isValidDescription(description.c_str()), 0);
}

/* 18. Description containing pipe character */
TEST(ValidationTest, DescriptionContainingPipe)
{
    EXPECT_EQ(isValidDescription("Food|Travel"), 0);
}