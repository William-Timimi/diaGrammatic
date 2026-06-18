# Quick Start Guide

## Getting Started in 5 Minutes

### 1. Launch the Application
```bash
./build/Release/uml_prompt_generator.exe
```

### 2. Create Your First Class Diagram

The application opens with a blank Class Diagram by default.

**Add a class:**
1. Look at the left sidebar "Components" panel
2. **Click once** on "Class" (or double-click)
3. A new class appears in the center of your view

**Edit the class:**
1. Click on the class to select it
2. Look at the right sidebar "Properties" panel
3. You'll see a form with sections:

   **Class Name:**
   - Change name to "User"

   **Comment:**
   - Type "Represents a user in the system"

   **Fields:**
   - Click "+ Add Field" three times
   - Field 1: `+` visibility, name: `id`, type: `string`
   - Field 2: `+` visibility, name: `name`, type: `string`
   - Field 3: `+` visibility, name: `email`, type: `string`

   **Methods:**
   - Click "+ Add Method" twice
   - Method 1: `+` visibility, name: `login`, params: `password: string`, return: `bool`
   - Method 2: `+` visibility, name: `logout`, return: `void`

4. **That's it!** Changes apply instantly - no Apply button needed!

**Add an interface:**
1. Click "Interface" in the left sidebar
2. An interface appears and is automatically selected
3. In properties panel (text editor for interfaces):
   ```
   interface IAuthenticatable
   +authenticate(credentials: object): bool
   ```
4. Changes apply instantly as you type!

(Note: Currently only Class components have the form-based editor. Interfaces and other components use a simple text editor.)

**Create a connection:**
1. Click the "Link" button at the bottom toolbar
2. Notice the left sidebar now shows connection types
3. Click on the User class
4. Click on the IAuthenticatable interface
5. A connection appears with auto-routing!

**Change connection type:**
The connection types depend on your diagram. For class diagrams, you can select from Association, Aggregation, Composition, Generalization, Realization, and Dependency in the left sidebar when the Link tool is active.

### 3. Add More Classes

Create a few more classes to build out your design:

**Post class:**
- Click "Class" in left sidebar
- Name: "Post"
- Comment: "A blog post"
- Fields: id, title, content, author (types: string, string, string, User)
- Method: publish() returns void
- Changes save automatically!

**Comment class:**
- Click "Class" again
- Name: "Comment"
- Fields: id, content, author, post (types: string, string, User, Post)
- Changes save automatically!

Connect them with associations using the Link tool.

### 4. Navigate Your Diagram

**Zoom:**
- Hold Ctrl and scroll mouse wheel
- Or use the +/- buttons at the bottom

**Pan:**
- Click "Pan" button (or press N)
- Click and drag to move around

**Minimap:**
- Look at the top-right corner
- Green rectangle shows your current view
- Click anywhere to jump to that location

### 5. Generate a Prompt

1. Click the "Prompt Generator" tab (rightmost tab)
2. Select preset: "Overview First"
3. Click "Generate Prompt"
4. See your diagram converted to LLM-friendly text!
5. Click "Copy to Clipboard"

Example output:
```markdown
# Class Diagram

## Overview

This diagram contains the following components:

- **User**: Represents a user in the system
- **IAuthenticatable**
- **Post**: A blog post
- **Comment**

## Relationships

- User -> IAuthenticatable
- Post -> User
- Comment -> User
- Comment -> Post

## Detailed Specifications

### User

**Description**: Represents a user in the system

**Fields**:
- +id: string
- +name: string
- +email: string

**Methods**:
- +login(password: string): bool
- +logout(): void

...
```

### 6. Save Your Work

1. File → Save (or Ctrl+S)
2. Choose a filename: `my_blog_system.uml`
3. Save!

The file contains:
- PlantUML-style logic at the top (human-readable)
- YAML styling at the bottom (positions, colors)

### 7. Try Other Diagram Types

**Create a Use Case Diagram:**
1. Diagram → New Use Case Diagram
2. Add Actors (stick figures)
3. Add Use Cases (ovals)
4. Connect them

**Create a Sequence Diagram:**
1. Diagram → New Sequence Diagram
2. Add Objects (with lifelines)
3. Use Link tool to create Messages between them

### 8. Use Groups

**Grouping components:**
1. Add a "Group" from the component palette
2. Resize it to encompass multiple components
3. Now they all move together!

## Tips & Tricks

### Editing Tips
- **Visibility markers**: Use `+` (public), `-` (private), `#` (protected), `~` (package)
- **Comments**: Start with `//` to add component descriptions
- **Types**: Always specify types for fields and return types for methods

### Navigation Tips
- Press **S** for Selection tool (most common)
- Press **N** for Navigation/Pan tool
- Press **L** for Link tool
- Use **Delete** key to remove selected items

### Workflow Tips
1. Start with high-level classes
2. Add fields and methods later
3. Create connections to show relationships
4. Use comments to document purpose
5. Generate prompt and refine

### Prompt Generation Tips
- **Overview First**: Best for general understanding
- **Names First**: Best when you want a quick reference
- **Grouped**: Best for focused code generation per class

## Next Steps

- Read the full [README.md](README.md) for complete documentation
- Review [design_decisions.md](design_decisions.md) for architecture details
- Explore all 6 diagram types
- Try the different connection types
- Experiment with the three prompt presets

## Need Help?

Common issues:

**Can't see my component**
- Use the minimap to locate it
- Press Ctrl+0 to reset zoom
- Click Navigation tool and pan around

**Connection not routing correctly**
- Connections auto-route around components
- Once you edit a connection manually, it becomes "sticky"
- Move the connected components to trigger re-routing

**Can't edit properties**
- Make sure you clicked "Apply" after editing
- Check that only one component is selected
- Right sidebar shows "Select a component..." when nothing is selected

**Lost my changes**
- Remember to save! Ctrl+S
- File is saved in custom .uml format
- You can open it later with File → Open

Enjoy creating UML diagrams and generating LLM prompts!
