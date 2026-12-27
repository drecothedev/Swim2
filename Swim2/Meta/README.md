
# Swim (historical notes)

> These notes describe an earlier vision and implementation snapshot. See the [project README](../../README.md) for the current status, research goal, and build instructions. Swim is a work in progress; examples below are not a specification of supported features.

### A language that allows for easy access to CPU and GPU hardware

#### Why another language? 
I think its easy to deny that the world needs another language. I wouldn't argure. I think building a language is just like creating a tool to solve a bigger problem. That is precisely what Swim is. It is a language I decided to start developing to stream line writing heterogeneous programs. This was inspired by the thought of having to write code in Metal and just how dreadful that experience felt. Initially i envisioned Swim as a just a Swift framework but after feedback from the Swift community and repeadatly facing limitations I decided to build a fully custom language to solve my problem. My goal for Swim is to build a high level language that has the speed capabilities to write systems programs and programs for the GPU. An example may look like this 

func squareNumber(int: x) returns: int {
// Comments. 
    return x * x;       
}

@gpu
func squareNumber(int: x) returns: int {
    return x * x; 
}

As you can see both languages use a high level syntax. The developer can choose to easily offload work from the CPU to the GPU. 
#### How the language works: 
As of now the language is a simple interpreted langauge. For now i  am focused on building a front end that will allow for optimized and customized IR for different hardware. The goal of this language to is to give developers a since of ease when writing programs for the GPU, and subsequently CPU programs. Syntax will be easy to read but also strict enough to easily follow to logic behind programs. The syntax takes great inspiration from Swift, Python, and some parts of C++. As of today, Swim uses recursive descent to parse source text and interprets the representation outputted.

#### Types supported by Swim
Double - This acts as the main representable of numbers


