#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>

class SavePresetOverlay : public juce::Component
{
public:
    std::function<void(const juce::String& folder,
                       const juce::String& name)> onSave;
    std::function<void()> onCancel;

    SavePresetOverlay()
    {
        // Subfolder field
        subfolderLabel.setText("Subfolder (optional):",
                               juce::dontSendNotification);
        subfolderLabel.setColour(juce::Label::textColourId,
                                 juce::Colour(0xffaaaaaa));
        subfolderLabel.setFont(juce::Font(
            juce::FontOptions().withHeight(11.0f)));
        addAndMakeVisible(subfolderLabel);

        subfolderEditor.setColour(juce::TextEditor::backgroundColourId,
                                  juce::Colour(0xff1c1c1e));
        subfolderEditor.setColour(juce::TextEditor::textColourId,
                                  juce::Colour(0xffcccccc));
        subfolderEditor.setColour(juce::TextEditor::outlineColourId,
                                  juce::Colour(0xff3a3a3a));
        subfolderEditor.setColour(juce::TextEditor::focusedOutlineColourId,
                                  juce::Colour(0xff7b2fbe));
        addAndMakeVisible(subfolderEditor);

        // Preset name field
        nameLabel.setText("Preset name:",
                          juce::dontSendNotification);
        nameLabel.setColour(juce::Label::textColourId,
                            juce::Colour(0xffaaaaaa));
        nameLabel.setFont(juce::Font(
            juce::FontOptions().withHeight(11.0f)));
        addAndMakeVisible(nameLabel);

        nameEditor.setColour(juce::TextEditor::backgroundColourId,
                             juce::Colour(0xff1c1c1e));
        nameEditor.setColour(juce::TextEditor::textColourId,
                             juce::Colour(0xffcccccc));
        nameEditor.setColour(juce::TextEditor::outlineColourId,
                             juce::Colour(0xff3a3a3a));
        nameEditor.setColour(juce::TextEditor::focusedOutlineColourId,
                             juce::Colour(0xff7b2fbe));
        addAndMakeVisible(nameEditor);

        // Save button
        saveButton.setButtonText("Save");
        saveButton.setColour(juce::TextButton::buttonColourId,
                             juce::Colour(0xff7b2fbe));
        saveButton.setColour(juce::TextButton::textColourOffId,
                             juce::Colour(0xffffffff));
        saveButton.onClick = [this]()
        {
            if (onSave)
                onSave(subfolderEditor.getText(),
                       nameEditor.getText());
        };
        addAndMakeVisible(saveButton);

        // Cancel button
        cancelButton.setButtonText("Cancel");
        cancelButton.setColour(juce::TextButton::buttonColourId,
                               juce::Colour(0xff2a2a2e));
        cancelButton.setColour(juce::TextButton::textColourOffId,
                               juce::Colour(0xffaaaaaa));
        cancelButton.onClick = [this]()
        {
            if (onCancel) onCancel();
        };
        addAndMakeVisible(cancelButton);

        // Return key saves
        nameEditor.onReturnKey = [this]()
        {
            if (onSave)
                onSave(subfolderEditor.getText(),
                       nameEditor.getText());
        };

        setSize(320, 210);
    }

    void setPresetName(const juce::String& name)
    {
        nameEditor.setText(name, false);
        nameEditor.selectAll();
    }

    void paint(juce::Graphics& g) override
    {
        // Dim the background
        g.fillAll(juce::Colour(0xaa000000));

        // Dialog box
        auto dialog = getDialogBounds();
        g.setColour(juce::Colour(0xff1c1c1e));
        g.fillRoundedRectangle(dialog.toFloat(), 8.0f);
        g.setColour(juce::Colour(0xff7b2fbe));
        g.drawRoundedRectangle(dialog.toFloat(), 8.0f, 1.5f);

        // Title
        g.setFont(juce::Font(juce::FontOptions()
                             .withHeight(13.0f)
                             .withStyle("Bold")));
        g.setColour(juce::Colour(0xff7b2fbe));
        g.drawText("Save Preset",
                   dialog.withHeight(32),
                   juce::Justification::centred, false);
    }

    void resized() override
    {
        auto dialog = getDialogBounds();
        int  pad    = 16;
        int  fieldH = 24;
        int  labelH = 16;
        int  y      = dialog.getY() + 36;
        int  x      = dialog.getX() + pad;
        int  w      = dialog.getWidth() - pad * 2;

        subfolderLabel.setBounds(x, y, w, labelH);
        y += labelH + 2;
        subfolderEditor.setBounds(x, y, w, fieldH);
        y += fieldH + 10;

        nameLabel.setBounds(x, y, w, labelH);
        y += labelH + 2;
        nameEditor.setBounds(x, y, w, fieldH);
        y += fieldH + 16;

        int btnW = (w - 8) / 2;
        saveButton  .setBounds(x,          y, btnW, 28);
        cancelButton.setBounds(x + btnW + 8, y, btnW, 28);
    }

    void mouseDown(const juce::MouseEvent& e) override
    {
        // Click outside dialog dismisses it
        if (!getDialogBounds().contains(e.getPosition()))
            if (onCancel) onCancel();
    }

    void visibilityChanged() override
    {
        if (isVisible())
            nameEditor.grabKeyboardFocus();
    }

private:
    juce::Rectangle<int> getDialogBounds() const
    {
        int dw = 300;
        int dh = 200;
        return { (getWidth()  - dw) / 2,
                 (getHeight() - dh) / 2,
                 dw, dh };
    }

    juce::Label      subfolderLabel, nameLabel;
    juce::TextEditor subfolderEditor, nameEditor;
    juce::TextButton saveButton, cancelButton;
};