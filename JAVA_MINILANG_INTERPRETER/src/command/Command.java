package command;
import java.util.TreeMap;
import model.Variable;
import exception.InterpreterException;
public abstract class Command
	{public abstract void execute(TreeMap<String, Variable> variables) throws InterpreterException;}