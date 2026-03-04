#pragma once
#include "tutorial.h"
#include "exceptions.h"

class TutorialValidator {
public:
    static void validate(const Tutorial& tutorial) {
        std::string errors;
        if (strlen(tutorial.getTitle()) == 0)
            errors += "Title cannot be empty.\n";
        if (strlen(tutorial.getPresenter()) == 0)
            errors += "Presenter cannot be empty.\n";
        if (tutorial.getMinutes() < 0 || tutorial.getSeconds() < 0 || tutorial.getSeconds() >= 60)
            errors += "Invalid duration.\n";
        if (tutorial.getLikes() < 0)
            errors += "Likes cannot be negative.\n";
        if (strlen(tutorial.getLink()) == 0)
            errors += "Link cannot be empty.\n";

        if (!errors.empty())
            throw ValidationException(errors);
    }
};
