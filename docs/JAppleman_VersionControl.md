# Instructions

Update this document where indicated [look for the brackets!]. Replace text inside the brackets with your own information. For example: Course Name should be the name of this course, and not the generic words "Course Name".

<br>

## Project & Portfolio I
- **Joshua Appleman**
- **11/29/2026**

This paper addresses some of the topic matter covered in research and activity this week. Be sure to include reference links below to the research and information you used to complete this assignment.

## Topic: Terminal

Professional developers use Terminal daily. It's essential to understand some fundamental commands to use the application.

Update the information below to demonstrate your knowledge on this topic.

**1. Using Terminal, there are essential commands to know.**

List the correct Terminal commands to do the actions listed below. Replace **CMD** with the correct command sequence. You can keep or enhance the brief description.

**The last bullet provides an example**.

- cls : Clear the Screen
- pwd : Print the "Working Directory"
- ls : List files and folders
- ls -la : List files and folders, including invisible files
-  ls -lh : List all files and folders, in human readable form
- cd foldername : Change directory
- cd / : Change directory, go to root directory
- cd ~ : Change directory and go to user home directory
- cd . . : Change directory, go up one folder level
- cd . ./. . : Change directory, go up two folder levels
- cd %USERPROFILE%\Desktop : Change directory to my desktop!

**2. Using Terminal...**

**Folder Drop:** Try typing "cd" followed by a space, and then drag a folder into terminal and press return. Test this out and describe your results below.

When I type `cd` followed by a space and drag a folder from File Explorer into Terminal, the folder's full path is inserted into the command line. Pressing Enter executes the command and changes the working directory to that folder. This is a convenient way to navigate directories without manually typing the entire folder path, especially when the folder is nested several levels deep.

## Topic: Version Control & Git

Version control, also known as revision control, records changes to a file or set of files over time so that you can recall specific versions later. In this class, we are learning Git. Update the information below where indicated.

**1. There are three types of version control.**

**Local Version Control:** Tracks changes to files on a single computer. It allows a user to save different versions of files and recover previous versions, but collaboration and backup are limited if the history only exists on that machine.

**Centralized Version Control (CVCS):** Stores the version history in a central server. Users check out files and commit changes to the central repository. This makes collaboration easier, but the central server becomes an important point of dependency.

**Distributed Version Control (DVCS):** Each user has a complete copy of the repository, including its history. Users can work locally, commit changes, branch, and merge, then synchronize with a remote repository. Git is a distributed version control system.

**2. Using Terminal, there are also essential Git commands to know.**

List the correct Git commands to do the actions listed below in Terminal. Replace CMD with the correct command and keep or enhance the brief description.

- git clone : Clone a repository
- git config : Set-up a global user name
- git config --global user.email "your-email@example.com" : Set-up a global email address (to match my GitHub account email)
- git status : Shows the current state of your directory and staging area
- git add . : Add modified files to the next commit
- git commit -m "Describe changes" : Make a commit with a new message
- git log : Show my commit history
- git --help : Show Git's help screen

**3. Connecting to GitHub using Terminal.**
HTTPS is the the correct way to connect to GitHub in this course. Describe how you connect to GitHub from Terminal using this protocol. What steps do you take?

To connect my local repository to GitHub using HTTPS, I follow these steps:

1. Create a repository on GitHub, or locate the repository I want to work with.
    
2. Click the **Code** button on GitHub and select the HTTPS connection option.
    
3. Copy the repository's HTTPS URL.
    
4. Open Terminal and navigate to the directory where I want the repository stored.
    
5. Run `git clone` followed by the copied HTTPS URL. This downloads the repository to my computer.
    
6. Navigate into the cloned repository using `cd repository-name`.
    
7. When authentication is required, sign in using GitHub's supported authentication process, such as browser authentication or a credential manager.
    
8. After making changes, stage and commit them locally.
    
9. Use `git push` to upload my commits to GitHub, or `git pull` to retrieve updates from the remote repository.
    

HTTPS allows Git to communicate with GitHub over a secure connection. GitHub does not accept regular account passwords for Git authentication over HTTPS, so authentication is completed through an approved method.

**4. Using .gitignore and Why it's Important**  
Most repositories contain a .gitignore file.

- What is the purpose of this file?
  <br>The `.gitignore` file tells Git which files or directories it should ignore when tracking changes. This is useful for keeping unnecessary files, temporary files, generated files, and sensitive local information from being added to the repository. It helps keep the repository organized and prevents files that do not belong in version control from being committed.

- What is the "**.DS_Store**" file and why would you want to ignore it?
  <br>`.DS_Store` is a file created by macOS that stores folder display settings, such as icon positions, window layout, and view preferences. It is generally not needed for a software project and can be different between users' computers. Ignoring it prevents unnecessary files from cluttering the repository.

- What other file or folder would you want to add to a .gitignore file and why?
  <br>I would want to ignore build output folders, such as `Debug/`, `Release/`, or other generated build directories. These folders contain compiled files and other output generated when building the program. They can be recreated from the source code, so storing them in Git is usually unnecessary. Ignoring them helps keep the repository smaller and focused on the source files, project files, and documentation needed to maintain the program.

<br>

# Reference Links

Replace the example references below with your own links and recommended resources. It is acceptable to provide multiple links for a single topic and to use material provided to you in this class. You are encouraged to link to your own independent research as well.

The resources I found most helpful were the GeeksforGeeks and Coddy and because they explain how version control works and provide examples of the commands used to manage a repository. I found the command references especially useful because I can use them as a guide while working on my own project. Using Git in my own C++ project has also helped me understand how commits, branches, and remote repositories fit into an actual development workflow instead of just memorizing commands.

**Terminal Commands**  
[Terminal Cheat Sheet - Command Line & Shell | Coddy](https://coddy.tech/cheat-sheets/terminal)

**Three Types of Version Control**  
[Version Control Systems - GeeksforGeeks](https://www.geeksforgeeks.org/git/version-control-systems/)

**Git Commands**  
[Git Cheat Sheet - GeeksforGeeks](https://www.geeksforgeeks.org/git/git-cheat-sheet/)

**Connecting to GitHub using Terminal**  
[How to Use HTTPS or SSH For Git? - GeeksforGeeks](https://www.geeksforgeeks.org/git/how-to-use-https-or-ssh-for-git/)

**Using .gitignore and Why it's Important**  
[Git Ignore and .gitignore - GeeksforGeeks](https://www.geeksforgeeks.org/git/git-ignore-and-gitignore/)
